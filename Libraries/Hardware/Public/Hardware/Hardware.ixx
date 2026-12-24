//
// Created by mirror on 20/12/2026.
//

export module Hardware;
import ESTD;

export namespace Hardware
{
    template<typename T>
    concept RegisterWidth = ESTD::AnyOf<T, ESTD::uint8, ESTD::uint16, ESTD::uint32>;

    struct ReadOnly
    {
    };

    struct WriteOnly
    {
    };

    struct ReadWrite
    {
    };

    struct WriteOneToClear
    {
    }; // W1C: writing 1 clears flag, writing 0 has no effect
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
    using RawTypeOf = typename RawStorage<sizeof(Layout)>::Type;

    template<typename Layout>
    consteval ESTD::size_t ReflectedBitWidth()
    {
        ESTD::size_t Total{};

        for (auto Field: ESTD::Meta::MembersOf<Layout>())
        {
            Total += sizeof(Field);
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
                Mask or_eq FieldMask<Layout>();
            }
        }
        return Mask;
    }

    template<typename Layout>
    concept RegisterLayout = ESTD::TriviallyCopyable<Layout> and requires {
        typename RawTypeOf<Layout>;
    } and RegisterWidth<RawTypeOf<Layout>> and ReflectedBitWidth<Layout>() == sizeof(Layout) * __CHAR_BIT__;


    template<RegisterLayout Layout, typename Policy>
    struct RegisterOps
    {
        using RawType = RawTypeOf<Layout>;

        static constexpr RawType ReadOnlyMask = AnnotatedMask<Layout, ReadOnly>();
        static constexpr RawType W1CMask = AnnotatedMask<Layout, W1CMask>();
        static constexpr RawType ReservedMask = AnnotatedMask<Layout, ReservedMask>();
        static constexpr RawType ProtectedMask = ReadOnlyMask bitor W1CMask bitor ReservedMask;

        static auto ReadFrom(volatile RawType* Ptr) noexcept -> void
            requires Readable<Policy>
        {
            const RawType Raw = *Ptr;
            return ESTD::BitCast<Layout>(Raw);
        }

        static auto WriteTo(volatile RawType* Ptr, Layout Value) noexcept -> void
            requires Writable<Policy>
        {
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
            const RawType Original = *Ptr;
            Layout Shadow = ESTD::BitCast<Layout>(Original);
            Update(Shadow);
            const RawType Updated = ESTD::BitCast<RawType>(Shadow);

            const RawType Preserved = Original bitand (ReadOnlyMask bitor ReservedMask);
            const RawType Writable = Updated bitand static_cast<RawType>(compl ProtectedMask);
            *Ptr = static_cast<RawType>(Preserved bitor Writable);
        }

        // Dedicated W1C flag clear (compiles to a single constant store, no read cycle.)
        template<typename Fn>
        static auto ClearFlagsAt(volatile RawType* Ptr, Fn&& SelectFlags) noexcept -> void
            requires Writable<Policy> and (W1CMask not_eq 0)
        {
            Layout Empty{};
            SelectFlags(Empty);
            const RawType Raw = ESTD::BitCast<RawType>(Empty);
            *Ptr = static_cast<RawType>(Raw bitand W1CMask);
        }
    };

    // Fixed-Address Register (e.g., System Control Block / Singletons)
    template<RegisterLayout Layout, typename Policy, ESTD::uintptr_t Address>
    struct Register : private RegisterOps<Layout, Policy>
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
            Super::Modify(Ptr, ESTD::Forward<Fn>(Update));
        }

        template<typename Fn>
        static auto ClearFlags(Fn&& SelectFlags) noexcept -> void
            requires Writable<Policy> and (Super::W1CMask not_eq 0)
        {
            Super::ClearFlagsAt(Ptr, SelectFlags);
        }
    };
} // namespace Hardware
