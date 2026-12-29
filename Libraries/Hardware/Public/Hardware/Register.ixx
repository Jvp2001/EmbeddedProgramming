//
// Created by mirror on 26/12/2026.
//

export module Hardware:Register;
import ESTD;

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
    template<BarrierKind Kind>
    struct BarrierBefore : BarrierKindTag<Kind>
    {
    };

    template<BarrierKind Kind>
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

        template<RegisterLayout Layout>
        struct BarrierScoped
        {
            constexpr BarrierScoped() noexcept
            {
                EmitBarrierForAnnotation<Layout, BarrierBefore>();
            }

            constexpr ~BarrierScoped() noexcept
            {
                EmitBarrierForAnnotation<Layout, BarrierAfter>();
            }
        };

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

        template<RegisterLayout Layout, template<BarrierKind> class Tag, BarrierKind Kind>
        constexpr void EmitIfFieldChanged(RawTypeOf<Layout> ChangedBits) noexcept
        {
            constexpr auto Mask = FieldBarrierMask<Layout, Tag, Kind>();
            if constexpr (Mask not_eq 0)
            {
                if (ChangedBits bitand Mask)
                {
                    EmitBarrier(Kind);
                }
            }
        }

        template<RegisterLayout Layout, template<BarrierKind> class Tag>
        constexpr void EmitFieldBarriersIfChanged(RawTypeOf<Layout> ChangedBits) noexcept
        {
            EmitIfFieldChanged<Layout, Tag, BarrierKind::CompilerOnly>(ChangedBits);
            EmitIfFieldChanged<Layout, Tag, BarrierKind::DataMemory>(ChangedBits);
            EmitIfFieldChanged<Layout, Tag, BarrierKind::DataSync>(ChangedBits);
            EmitIfFieldChanged<Layout, Tag, BarrierKind::InstSync>(ChangedBits);
        }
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
            Detail::BarrierScoped<Layout> Scope{};

            RawType Raw = ESTD::BitCast<RawType>(Value);
            Raw and_eq static_cast<RawType>(compl ProtectedMask);
            *Ptr = Raw;
        }


        // Single-transaction Read-Modify-Write:
        // - Preserves ReadOnly and Reserved hardware bits
        // - Writes 0 to WriteOneToClear bits so pending flags are NOT clobbered!
        template<typename Fn>
        static auto ModifyAt(volatile RawType* Ptr, Fn&& Update) noexcept -> void
            requires Modifiable<Policy>
        {
            Detail::BarrierScoped<Layout> Scope{};

            const RawType Original = *Ptr;
            Layout Shadow = ESTD::BitCast<Layout>(Original);
            Update(Shadow);
            const RawType Updated = ESTD::BitCast<RawType>(Shadow);

            const RawType Preserved = Original bitand (ReadOnlyMask bitor ReservedMask);
            const RawType WritableBits = Updated bitand static_cast<RawType>(compl ProtectedMask);
            const auto Changed = static_cast<RawType>((Original xor Updated) bitand compl ProtectedMask);

            Detail::EmitFieldBarriersIfChanged<Layout, BarrierBefore>(Changed);
            *Ptr = static_cast<RawType>(Preserved bitor WritableBits);
            Detail::EmitFieldBarriersIfChanged<Layout, BarrierAfter>(Changed);
        }

        // Dedicated W1C flag clear (compiles to a single constant store, no read cycle.)
        template<typename Fn>
        static constexpr auto ClearFlagsAt(volatile RawType* Ptr, Fn&& SelectFlags) noexcept -> void
            requires Writable<Policy> and (W1CMask not_eq 0)
        {
            Layout Empty{};
            SelectFlags(Empty);
            const RawType Raw = ESTD::BitCast<RawType>(Empty);
            *Ptr = static_cast<RawType>(Raw bitand W1CMask);

            Detail::EmitBarrierForAnnotation<Layout, BarrierAfter>();
        }
    };

    // Fixed-Address Register (e.g., System Control Block / Singletons)
    template<RegisterLayout Layout, typename Policy, ESTD::uintptr_t Address>
    struct Register : RegisterOps<Layout, Policy>
    {
        using Super = RegisterOps<Layout, Policy>;
        using RawType = Super::RawType;

        static inline volatile RawType* const Ptr = reinterpret_cast<volatile RawType*>(Address);

        static Layout Read() noexcept
            requires Readable<Policy>
        {
            return Super::ReadFrom(Ptr);
        }

        static auto Write(Layout Value) noexcept -> void
            requires Writable<Policy>
        {
            Super::WriteTo(Ptr, Value);
        }

        template<typename Fn>
        static auto Modify(Fn&& Update) noexcept -> void
            requires Modifiable<Policy>
        {
            Super::ModifyAt(Ptr, ESTD::Forward<Fn>(Update));
        }

        template<typename Fn>
        static auto ClearFlags(Fn&& SelectFlags) noexcept -> void
            requires Writable<Policy> and (Super::W1CMask not_eq 0)
        {
            Super::ClearFlagsAt(Ptr, SelectFlags);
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
            return reinterpret_cast<volatile RawType*>(BaseAddress);
        }

        static auto Read(ESTD::uintptr_t BaseAddress) noexcept -> RawType*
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
