//
// Created by mirror on 26/12/2026.
//

export module Hardware:Register;
import ESTD;
#include "ESTD/Macros.h"

export namespace Hardware
{
    template<typename T>
    concept RegisterWidth = ESTD::SameAs<T, ESTD::uint8> or ESTD::SameAs<T, uint16> or ESTD::SameAs<T, uint32>;

    struct ReadOnly
    {
    };

    struct WriteOnly
    {
    };

    template<auto V>
    struct WriteSpecificValue
    {
        static constexpr auto Value = V;
    };

    struct ReadWrite
    {
    };

    struct SyncAfterWrites
    {
    };


    struct WriteOneToClear
    {
    }; // W1C: writing 1 clears flag, writing 0 has no effect

    using WriteOneToReset = WriteOneToClear;
    struct Reserved
    {
    }; // Must be preserved or written as 0

    template<typename Policy>
    concept Readable = ESTD::AnyOf<Policy, ReadOnly, ReadWrite>;
    template<typename Policy>
    concept Writable = ESTD::AnyOf<Policy, WriteOnly, ReadWrite>;
    template<typename Policy>
    concept Modifiable = Writable<Policy> && Readable<Policy>;

    template<ESTD::size_t Bytes>
    struct RawStorage;

    template<>
    struct RawStorage<1> : ESTD::WithType<ESTD::uint8>
    {
    };

    template<>
    struct RawStorage<2> : ESTD::WithType<ESTD::uint16>
    {
    };

    template<>
    struct RawStorage<4> : ESTD::WithType<ESTD::uint32>
    {
    };

    template<typename Layout>
    using RawTypeOf = RawStorage<sizeof(Layout)>::Type;

    template<typename Layout>
    consteval ESTD::size_t ReflectedBitWidth()
    {
        ESTD::size_t Total{};

        for ([[maybe_unused]] auto Field: ESTD::Meta::MembersOf<Layout>())
        {
            Total += ESTD::Meta::BitSizeOf(Field);
        }
        return Total;
    }

    template<typename Layout>
    consteval RawTypeOf<Layout> FieldMask(ESTD::Meta::Info Field)
    {
        using RawType = RawTypeOf<Layout>;
        const ESTD::size_t Width = ESTD::Meta::BitSizeOf(Field);
        const ESTD::size_t Offset = static_cast<ESTD::size_t>(ESTD::Meta::BitOffsetOf(Field));


        const RawType Ones = Width == ESTD::NumericLimits<RawType>::Digits
                                     ? ESTD::NumericLimits<RawType>::Max()
                                     : static_cast<RawType>((RawType{1} << Width) - 1);
        return static_cast<RawType>(Ones << Offset);
    }

    template<typename Layout, typename Tag>
    consteval RawTypeOf<Layout> AnnotatedMask()
    {
        using RawType = RawTypeOf<Layout>;
        RawType Mask{};
        for (auto Field: ESTD::Meta::MembersOf<Layout>())
        {
            if (ESTD::Meta::HasAnnotation<Tag>(Field))
            {
                Mask or_eq FieldMask<Layout>(Field);
            }
        }
        return Mask;
    }

    template<typename Layout>
    concept RegisterLayout = ESTD::TriviallyCopyable<Layout> and requires {
        typename RawTypeOf<Layout>;
    } and RegisterWidth<RawTypeOf<Layout>> and ReflectedBitWidth<Layout>() == sizeof(Layout) * __CHAR_BIT__;

    enum struct BarrierKind : ESTD::uint8
    {
        CompilerOnly, // asm volatile("" ::: "memory") - 0 cycles
        DataMemory, // dmb sy - orders memory accesses
        DataSync, // dsb sy - drains Cortex-M7 write buffer (RCC, W1C IRQ flags, WFI)
        InstSync // isb sy - flushes CPU instruction pipeline (MPU, SCB, PRIMASK)
    };

    // Reflection annotation tags for register layouts (and/or individual fields)
    template<BarrierKind K>
    struct BarrierKindTag
    {
        BarrierKind Kind{K};
    };
    template<BarrierKind Kind = BarrierKind::DataSync>
    struct BarrierBefore : BarrierKindTag<Kind>
    {
    };

    template<BarrierKind Kind = BarrierKind::DataSync>
    // DataSync is the default.
    struct BarrierAfter : BarrierKindTag<Kind>
    {
    };


} // namespace Hardware
namespace Hardware
{
    namespace Detail
    {
        constexpr auto EmitBarrier(BarrierKind Kind)
        {
            switch (Kind)
            {
                using enum BarrierKind;
                case CompilerOnly:
                    asm volatile("" ::: "memory");
                    break;
                case DataMemory:
                    asm volatile("dmb 0xF" ::: "memory");
                    break;
                case DataSync:
                    asm volatile("dsb 0xF" ::: "memory");
                    break;
                case InstSync:
                    asm volatile("isb 0xF" ::: "memory");
                    break;
            }
        }

        // Tag is BarrierBefore or BarrierAfter; each BarrierKind makes a distinct annotation type.
        template<RegisterLayout Layout, template<BarrierKind> class Tag, BarrierKind Kind>
        constexpr void EmitIfAnnotated() noexcept
        {
            if constexpr (ESTD::Meta::HasAnnotation<Tag<Kind>>(^^Layout))
            {
                EmitBarrier(Kind);
            }
        }

        template<RegisterLayout Layout, template<BarrierKind> class Tag>
        constexpr void EmitBarrierForAnnotation() noexcept
        {
            EmitIfAnnotated<Layout, Tag, BarrierKind::CompilerOnly>();
            EmitIfAnnotated<Layout, Tag, BarrierKind::DataMemory>();
            EmitIfAnnotated<Layout, Tag, BarrierKind::DataSync>();
            EmitIfAnnotated<Layout, Tag, BarrierKind::InstSync>();
        }

        // Bits of all fields annotated with Tag<Kind>.
        template<RegisterLayout Layout, template<BarrierKind> class Tag, BarrierKind Kind>
        consteval auto FieldBarrierMask() -> RawTypeOf<Layout>
        {
            RawTypeOf<Layout> Mask{0};
            for (auto Field: ESTD::Meta::MembersOf<Layout>())
            {
                if (ESTD::Meta::HasAnnotation<Tag<Kind>>(Field))
                {
                    Mask or_eq FieldMask<Layout>(Field);
                }
            }
            return Mask;
        }

        template<BarrierKind Kind>
        consteval ESTD::uint8 BarrierBit() noexcept
        {
            return static_cast<ESTD::uint8>(1U << static_cast<ESTD::uint8>(Kind));
        }

        template<RegisterLayout Layout, template<BarrierKind> class Tag>
        consteval ESTD::uint8 LayoutBarrierMask() noexcept
        {
            ESTD::uint8 Mask = 0;
            if constexpr (ESTD::Meta::HasAnnotation<Tag<BarrierKind::CompilerOnly>>(^^Layout))
                Mask |= BarrierBit<BarrierKind::CompilerOnly>();
            if constexpr (ESTD::Meta::HasAnnotation<Tag<BarrierKind::DataMemory>>(^^Layout))
                Mask |= BarrierBit<BarrierKind::DataMemory>();
            if constexpr (ESTD::Meta::HasAnnotation<Tag<BarrierKind::DataSync>>(^^Layout))
                Mask |= BarrierBit<BarrierKind::DataSync>();
            if constexpr (ESTD::Meta::HasAnnotation<Tag<BarrierKind::InstSync>>(^^Layout))
                Mask |= BarrierBit<BarrierKind::InstSync>();
            return Mask;
        }

        template<RegisterLayout Layout, template<BarrierKind> class Tag>
        constexpr ESTD::uint8 ResolveBarrierMask(RawTypeOf<Layout> ChangedBits) noexcept
        {
            ESTD::uint8 Mask = LayoutBarrierMask<Layout, Tag>();

            auto CheckField = [&]<BarrierKind Kind>()
            {
                constexpr auto FMask = FieldBarrierMask<Layout, Tag, Kind>();
                if constexpr (FMask != 0)
                {
                    if (ChangedBits & FMask)
                    {
                        Mask |= BarrierBit<Kind>();
                    }
                }
            };

            CheckField.template operator()<BarrierKind::CompilerOnly>();
            CheckField.template operator()<BarrierKind::DataMemory>();
            CheckField.template operator()<BarrierKind::DataSync>();
            CheckField.template operator()<BarrierKind::InstSync>();
            return Mask;
        }

        constexpr void EmitBarrierMask(ESTD::uint8 Mask) noexcept
        {
            if (Mask == 0)
                return;

            if (Mask & BarrierBit<BarrierKind::CompilerOnly>())
            {
                asm volatile("" ::: "memory");
            }
            if (Mask & BarrierBit<BarrierKind::DataMemory>())
            {
                asm volatile("dmb 0xF" ::: "memory");
            }
            if (Mask & BarrierBit<BarrierKind::DataSync>())
            {
                asm volatile("dsb 0xF" ::: "memory");
            }
            if (Mask & BarrierBit<BarrierKind::InstSync>())
            {
                asm volatile("isb 0xF" ::: "memory");
            }
        }


        template<RegisterLayout Layout>
        struct ScopedBarrier
        {
            RawTypeOf<Layout> ActiveBits{0};
            constexpr explicit ScopedBarrier(RawTypeOf<Layout> ChangedBits = 0) noexcept : ActiveBits{ChangedBits}
            {
                EmitBarrierMask(ResolveBarrierMask<Layout, BarrierBefore>(ActiveBits));
            }

            constexpr ~ScopedBarrier() noexcept
            {
                EmitBarrierMask(ResolveBarrierMask<Layout, BarrierAfter>(ActiveBits));
            }
        };

    } // namespace Detail
} // namespace Hardware
export namespace Hardware
{


    template<RegisterLayout Layout, typename Policy>
    struct RegisterOps
    {
        using RawType = RawTypeOf<Layout>;

        static constexpr RawType ReadOnlyMask = AnnotatedMask<Layout, ReadOnly>();
        static constexpr RawType W1CMask = AnnotatedMask<Layout, WriteOneToClear>();
        static constexpr RawType ReservedMask = AnnotatedMask<Layout, Reserved>();
        static constexpr RawType ProtectedMask = ReadOnlyMask bitor W1CMask bitor ReservedMask;

        static constexpr auto ReadFrom(volatile RawType* Ptr) noexcept -> Layout
            requires Readable<Policy>
        {
            const RawType Raw = *Ptr;
            return ESTD::BitCast<Layout>(Raw);
        }

        static constexpr auto WriteTo(volatile RawType* Ptr, Layout Value) noexcept -> void
            requires Writable<Policy>
        {

            RawType Raw = ESTD::BitCast<RawType>(Value);
            Raw and_eq static_cast<RawType>(compl ProtectedMask);
            Detail::ScopedBarrier<Layout> Scoped{Raw};
            *Ptr = Raw;
        }


        // Single-transaction Read-Modify-Write:
        // - Preserves ReadOnly and Reserved hardware bits
        // - Writes 0 to WriteOneToClear bits so pending flags are NOT clobbered!
        template<typename Fn>
        static auto ModifyAt(volatile RawType* Ptr, Fn&& Update) noexcept -> void
            requires Modifiable<Policy>
        {


            const RawType Original = *Ptr;
            Layout Shadow = ESTD::BitCast<Layout>(Original);
            Update(Shadow);
            const RawType Updated = ESTD::BitCast<RawType>(Shadow);

            const RawType Preserved = Original bitand (ReadOnlyMask bitor ReservedMask);
            const RawType WritableBits = Updated bitand static_cast<RawType>(compl ProtectedMask);
            const auto Changed = static_cast<RawType>((Original xor Updated) bitand compl ProtectedMask);

            Detail::ScopedBarrier<Layout> Scope{Changed};
            *Ptr = static_cast<RawType>(Preserved bitor WritableBits);
        }

        // Dedicated W1C flag clear (compiles to a single constant store, no read cycle.)
        template<typename Fn>
        static constexpr auto ClearFlagsAt(volatile RawType* Ptr, Fn&& SelectFlags) noexcept -> void
            requires Writable<Policy> and (W1CMask not_eq 0)
        {
            Layout Empty{};
            SelectFlags(Empty);
            const auto Flags = static_cast<RawType>(ESTD::BitCast<RawType>(Empty) bitand W1CMask);

            Detail::ScopedBarrier<Layout> Scope{Flags};
            *Ptr = Flags;
        }
    };

    // Fixed-Address Register (e.g., System Control Block / Singletons)
    template<RegisterLayout Layout, typename Policy, ESTD::uintptr_t Address>
    struct Register : RegisterOps<Layout, Policy>
    {
        using Super = RegisterOps<Layout, Policy>;
        using RawType = Super::RawType;

        FORCEINLINE static volatile RawType* Ptr()
        {
            return reinterpret_cast<volatile RawType*>(Address);
        }

        static Layout Read() noexcept
            requires Readable<Policy>
        {
            return Super::ReadFrom(Ptr());
        }

        static auto Write(Layout Value) noexcept -> void
            requires Writable<Policy>
        {
            Super::WriteTo(Ptr(), Value);
        }

        template<typename Fn>
        static auto Modify(Fn&& Update) noexcept -> void
            requires Modifiable<Policy>
        {
            Super::ModifyAt(Ptr(), ESTD::Forward<Fn>(Update));
        }

        template<typename Fn>
        static auto ClearFlags(Fn&& SelectFlags) noexcept -> void
            requires Writable<Policy> and (Super::W1CMask not_eq 0)
        {
            Super::ClearFlagsAt(Ptr(), SelectFlags);
        }
    };

    // Offset-Based Peripheral Register (for multi-instance UART0, UART1, SPI0...)
    template<RegisterLayout Layout, typename Policy, ESTD::uintptr_t Offset>
    struct OffsetRegister : private RegisterOps<Layout, Policy>
    {
        using Super = RegisterOps<Layout, Policy>;
        using RawType = Super::RawType;
        static auto PtrAt(ESTD::uintptr_t BaseAddress) noexcept -> volatile RawType*
        {
            return reinterpret_cast<volatile RawType*>(BaseAddress + Offset);
        }

        static auto Read(ESTD::uintptr_t BaseAddress) noexcept -> Layout
            requires Readable<Policy>
        {
            return Super::ReadFrom(PtrAt(BaseAddress));
        }

        static auto Write(ESTD::uintptr_t BaseAddress, Layout Val) noexcept -> void
            requires Writable<Policy>
        {
            return Super::WriteTo(PtrAt(BaseAddress), Val);
        }

        template<typename Fn>
        static auto Modify(ESTD::uintptr_t BaseAddress, Fn&& Update) noexcept -> void
            requires Modifiable<Policy>
        {
            return Super::ModifyAt(PtrAt(BaseAddress), ESTD::Forward<Fn>(Update));
        }

        template<typename Fn>
        static auto ClearFlags(ESTD::uintptr_t BaseAddress, Fn&& SelectFlags) noexcept -> void
            requires Writable<Policy> and (Super::W1CMask not_eq 0)
        {
            Super::ClearFlagsAt(PtrAt(BaseAddress), ESTD::Forward<Fn>(SelectFlags));
        }
    };
} // namespace Hardware
