//
// Created by mirror on 17/12/2026.
//

export module ESTD:Span;
import :BaseTypes;
import :Iterators;


namespace ESTD
{
    export inline constexpr size_t DynamicExtent = static_cast<size_t>(-1);

    namespace Detail
    {
        // Static extent storage: 0 bytes
        template<size_t Extent>
        struct ExtentStorage
        {
            constexpr ExtentStorage() noexcept = default;

            explicit constexpr ExtentStorage(size_t) noexcept
            {
            }

            static constexpr size_t Size() noexcept
            {
                return Extent;
            }
            static constexpr size_t size() noexcept
            {
                return Extent;
            }
        };

        // Static extent storage: 1 size_t word
        template<>
        struct ExtentStorage<DynamicExtent>
        {
            size_t StorageSize{};

            constexpr ExtentStorage() noexcept = default;

            explicit constexpr ExtentStorage(size_t S) noexcept : StorageSize{S}
            {
            }

            constexpr size_t Size() const noexcept
            {
                return StorageSize;
            }
            constexpr size_t size() const noexcept
            {
                return StorageSize;
            }
        };
    } // namespace Detail

    export template<typename T, size_t Ext = DynamicExtent>
    class Span
    {
    public:
        static constexpr size_t Extent = Ext;

        constexpr Span() noexcept
            requires(Extent == DynamicExtent or Extent == 0)
        = default;

        // Raw C array constructor (auto-deduces static Extent = N).

        constexpr Span(T* Ptr, size_t Count) noexcept : ContiguousData{Ptr}, ExtentStorage{Count}
        {
        }

        template<size_t N>
            requires(Extent == DynamicExtent or Extent == N)
        constexpr Span(T (&Ptr)[N]) noexcept : Span{Ptr, N}
        {
        }


        // Construct automatically from ANY ContiguousRange (Array, FixedVector, another Span).
        template<ContiguousRange TR>
            requires(not SameAs<RemoveCVRef_T<TR>, Span>)
        constexpr explicit(Extent not_eq DynamicExtent) Span(TR&& R) noexcept : Span{R.data(), R.Size()}
        {
        }

        // Implicit conversion from static Span<U, N> to dynamic Span<T, DynamicExtent>
        template<typename U, size_t OtherExtent>
            requires(OtherExtent not_eq DynamicExtent and (Extent == DynamicExtent or Extent == OtherExtent)

                     and ConvertibleTo<U (*)[], T((*)[])>)
        constexpr Span(const Span<U, OtherExtent>& Other) noexcept : ContiguousData(Other.Data())
        {
        }

        constexpr auto begin() const noexcept -> T*
        {
            return ContiguousData;
        }

        constexpr auto end() const noexcept -> T*
        {
            return ContiguousData + Size();
        }

        constexpr auto Begin() const noexcept -> T*
        {
            return ContiguousData;
        }

        constexpr auto End() const noexcept -> T*
        {
            return ContiguousData + Size();
        }

        [[nodiscard]] constexpr auto size() const noexcept -> size_t
        {
            return ExtentStorage.Size();
        }

        constexpr auto Size() const noexcept -> size_t
        {
            return size();
        }


        constexpr auto SizeBytes() const noexcept -> size_t
        {
            return size() * sizeof(T);
        }


        [[nodiscard]] constexpr bool empty() const noexcept
        {
            return size() == 0;
        }

        [[nodiscard]] constexpr bool Empty() const noexcept
        {
            return empty();
        }

        [[nodiscard]] constexpr Span SubSpan(size_t Offset, size_t Count) const noexcept
        {
            return {ContiguousData + Offset, Count};
        }

        [[nodiscard]] constexpr auto operator[](size_t Index) const noexcept -> T&
        {
            return ContiguousData[Index];
        }

        Span operator[](size_t Offset, size_t Count) const noexcept
        {
            return SubSpan(Offset, Count);
        }

        template<size_t Count>
            requires(Count <= Extent)
        constexpr Span<T, Count> First() const noexcept
        {
            return {ContiguousData, Count};
        }

        template<size_t Count>
            requires(Count <= Extent)
        constexpr Span Last() const noexcept
        {
            return {ContiguousData + (Size() - Count), Count};
        }

        constexpr auto Data() const noexcept -> T*
        {
            return ContiguousData;
        }

        constexpr auto data() const noexcept -> T*
        {
            return Data();
        }


        template<size_t Offset, size_t Count = DynamicExtent>
            requires(Offset <= Extent) and (Count == DynamicExtent or Count <= Extent - Offset)
        constexpr auto SubSpan() const noexcept
        {
            if constexpr (Count not_eq DynamicExtent)
            {
                return Span<T, Count>(Data() + Offset, Count - Offset);
            }
            else if constexpr (Extent not_eq DynamicExtent)
            {
                return Span<T, Extent - Offset>(Data() + Offset, Extent - Offset);
            }
            return Span<T>(Data() + Offset, Extent - Offset);
        }


        // Runtime dynamic slicing (always returns Span<T, DynamicExtent>).
        constexpr Span<T> First(size_t Count) const noexcept
        {
            return {ContiguousData, Count};
        }


        constexpr Span<T> Last(size_t Count) const noexcept
        {
            return {ContiguousData + (Size() - Count), Count};
        }

    private:
        T* ContiguousData{};

        [[no_unique_address]] Detail::ExtentStorage<Extent> ExtentStorage{};
    };

    template<typename T, size_t N>
    Span(T (&)[N]) -> Span<T>;

    template<ContiguousRange TR>
    Span(TR&&) -> Span<RemoveReference_T<RangeReference_T<TR>>>;
} // namespace ESTD
