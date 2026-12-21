//
// Created by mirror on 19/12/2026.
//

export module ESTD:Algorithms;
import :BaseTypes;
import :Concepts;
import :Iterators;
import :Move;
import :MemoryOperations;

extern "C" int memcmp(const void* Lhs, const void* Rhs, ESTD::size_t Count)
{
    const auto* A = static_cast<const uint8_t *>(Lhs);
    const auto* B = static_cast<const uint8_t *>(Rhs);

    for (size_t I = 0; I < Count; I++)
    {
        if (A[I] not_eq B[I])
        {
            return A[I] < B[I] ? -1 : 1;
        }
    }

    return 0;
}

namespace ESTD
{
    export template<InputIterator InIt, typename Sent, OutputIterator<IterValue_T<InIt> > OutIt>
        requires SentinelFor<Sent, InIt>
    constexpr auto Copy(InIt First, Sent Last, OutIt Destination) noexcept
    {
        if constexpr (ContiguousIterator<InIt> and ContiguousIterator<OutIt>
                      and SameAs<IterValue_T<InIt>, IterValue_T<OutIt> > and TriviallyCopyable<IterValue_T<InIt> >)
        {
            using T = IterValue_T<InIt>;
            const auto Count = static_cast<size_t>(Last - First);
            if (Count > 0)
            {
                __builtin_memcpy(&*Destination, &*First, Count * sizeof(T));
            }
            return Destination + Count;
        }
        else
        {
            for (; First != Last; ++First, ++Destination)
            {
                *Destination = *First;
            }
        }
        return Destination;
    }

    export template<Range R, OutputIterator<RangeValue_T<R> > OutIt>
    constexpr auto Copy(R&& InRange, OutIt Destination) noexcept
    {
        return Copy(InRange.begin(), InRange.end(), Destination);
    }

    export template<typename It, typename Sent, typename T>
        requires SentinelFor<Sent, It>
    constexpr auto Fill(It First, Sent Last, const T& Value) noexcept -> void
    {
        if constexpr (ContiguousIterator<It> and sizeof(IterValue_T<It>) == 1 and TriviallyCopyable<IterValue_T<T> >)
        {
            const size_t Count = static_cast<size_t>(Last - First);
            if (Count > 0)
            {
                __builtin_memset(&*First, static_cast<int>(Value), Count);
            }
        }
        else
        {
            for (; First != Last; ++First)
            {
                *First = Value;
            }
        }
    }


    namespace Detail
    {
        // Poison-pill declaration: satisfies first-phase lookup while forcing ADL-only resolution!
        template<typename T>
        void swap(T&, T&) = delete;

        template<typename T>
        void Swap(T& a, T& b) = delete;

        template<typename T, typename U>
        concept HasAdlSwap = requires(T&& A, U&& B)
        {
            swap(static_cast<T &&>(A), static_cast<U &&>(B));
        } or requires(T&& A, U&& B)
        {
            Swap(static_cast<T &&>(A), static_cast<U &&>(B));
        };

        struct SwapFn
        {
            // Custom ADl Swap(a, b), or swap(a, b), if provided by user type.
            template<typename T, typename U>
                requires (not HasAdlSwap<T &, T &> and MoveConstructible<T> and AssignableFrom<T &, T>)
            constexpr void operator()(T&& A, U&& B) const noexcept
            {
                swap(A, B);
            }

            // Fallback 3-step move swap when no custom ADL swap exists
            template<typename T, typename U>
                requires(not HasAdlSwap<T &, T &> and MoveConstructible<T> and AssignableFrom<T &, T>)
            constexpr void operator()(T& A, U& B) const noexcept
            {
                auto Tmp = static_cast<T &&>(A);
                A = static_cast<T &&>(B);
                B = static_cast<T &&>(Tmp);
            }

            // Array overload
            template<typename T, size_t N>
                requires requires(T& X, T& Y)
                {
                    Declval<const SwapFn &>()(X, Y);
                }
            constexpr void operator()(T& X, T& Y) const noexcept
            {
                for (size_t I = 0; I < N; ++I)
                {
                    (*this)(X, Y);
                }
            }
        };
    }


    export inline constexpr Detail::SwapFn Swap {};

    export template<typename Fn, typename... Args>
    concept Predicate = IsInvocable_V<Fn, Args...> and
                        ConvertibleTo<decltype(Declval<Fn>()((Declval<Args>())...)), bool>;

    export template<typename It, typename Sent, typename PredicateType>
        requires SentinelFor<Sent, It> and Predicate<PredicateType, IterReference_T<It> >
    constexpr It FindIf(It First, It Last, PredicateType Pred) noexcept
    {
        for (; First != Last; ++First)
        {
            if (Pred(*First))
                return First;
        }
        return Last;
    }

    export template<Range R, typename Sent, typename PredicateType>
        requires Predicate<PredicateType, RangeReference_T<R>>
    constexpr Iterator_T<R> FindIf(R&& InRange, PredicateType Pred) noexcept
    {
        return FindIf(InRange.begin(), InRange.end(), Move(Pred));
    }
    // --- Equal (Iterator + Sentinel) ---
    export template <InputIterator It1, typename Sent1, InputIterator It2, typename Sent2>
    requires SentinelFor<Sent1, It1> && SentinelFor<Sent2, It2>
    constexpr bool Equal(It1 First1, Sent1 Last1, It2 First2, Sent2 Last2) noexcept
    {
        // 1. O(1) size mismatch shortcut when both sentinels support (last - first)
        if constexpr (SizedSentinelFor<Sent1, It1> and  SizedSentinelFor<Sent2, It2>)
        {
            if (Last1 - First1 not_eq Last2 - First2)
            {
                return false;
            }
        }

        // 2. Hardware-accelerated __builtin_memcmp fast path for contiguous raw bytes/ints
        if constexpr (ContiguousIterator<It1> and  ContiguousIterator<It2> and
            SameAs<IterValue_T<It1>, IterValue_T<It2>> and Integral<IterValue_T<It2>>)
        {
            const size_t Count = static_cast<size_t>(Last1 - First1);
            return Count == 0 or __builtin_memcmp(&*First1, &*First2, sizeof(IterValue_T<It1>) * Count) == 0;
        }

        // 3. General element-by-element loop (works on RingIterator, streams, structs)
        for (; First1 not_eq Last1 and First2 not_eq  Last2; ++First1, ++First2)
        {
            if (not (*First1 == *First2))
            {
                return false;
            }
        }
        return First1 == Last1 and First2 == Last2;
    }
    export template<Range R1, Range R2>
    constexpr bool Equal(R1&& InRange1, R2&& InRange2) noexcept
    {
        return Eqaul(InRange1.begin(), InRange1.end(), InRange2.begin(), InRange2.end());
    }


    export template<ContiguousRange R>
    requires TriviallyCopyable<RangeValue_T<R>>
    constexpr auto SecureZero(R&& Buffer) noexcept -> void
    {
        if (Buffer.size() > 0)
        {
            using Elem = RemoveReference_T<RangeReference_T<R>>;
            auto* RawPtr = const_cast<RemoveCV_T<Elem*>>(Buffer.data());

            MemSetExplicit(RawPtr, 0, Buffer.size() * sizeof(Elem));
        }


    }

}
