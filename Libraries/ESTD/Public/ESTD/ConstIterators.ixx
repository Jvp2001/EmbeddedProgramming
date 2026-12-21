//
// Created by mirror on 19/12/2026.
//

export module ESTD:ConstIterators;
import :BaseTypes;
import :Iterators;

namespace ESTD
{

    export template<InputIterator It>
    using IterConstReference_T = Conditional_T<LValueReference<It>, const RemoveReference_T<IterReference_T<It> > &,
        const IterValue_T<It>>;


    //Helper concept: true if dereferencing It already yields a const-qualified type
    template<typename It>
    concept ConstantIterator = InputIterator<It> and SameAs<IterConstReference_T<It>, IterReference_T<It> >;


    export template<InputIterator It>
    using IterConstReference_T = Conditional_T<LValueReference<It>, const RemoveReference_T<IterReference_T<It> > &,
        const IterValue_T<It>>;



    // True if R is a Range whose iterator is already read-only (ConstantIterator)
    template<typename R>
    concept ConstantRange = Range<R> and ConstantIterator<R>;




    export template<InputIterator It>
    class BasicConstIterator
    {
    public:
        using IteratorConcept = IterConcept<It>; // Preserves ContiguousIteratorTag when It is T*
        using ValueType = IterValue_T<It>; // Required by IteratorTraits

        // Implicit conversion from a mutable iterator to its const wrapper
        template<ConvertibleTo<It> U>
        constexpr BasicConstIterator(BasicConstIterator<U> Other) noexcept
            : Current {Other.Base()}
        {
        }

        constexpr const auto Base() const & noexcept -> It&
        {
            return Current;
        }

        constexpr auto Base() && noexcept -> It
        {
            return Move(Current);
        }


        constexpr auto operator*() const noexcept -> IterConstReference_T<It>
        {
            return *Current;
        }

        constexpr auto operator->() const noexcept -> ValueType *
        {
            return &*Current;
        }

        constexpr auto operator[](IterDifference_T<It> N) const noexcept -> IterConstReference_T<It> requires
            RandomAccessIterator<It>
        {
            return Current[N];
        }

        constexpr auto operator++() noexcept -> BasicConstIterator&
        {
            ++Current;
            return *this;
        }

        constexpr auto operator++(int) noexcept -> BasicConstIterator
        {
            auto Temp = Current;
            ++(*this);
            return Temp;
        }

        constexpr auto operator--() noexcept -> BasicConstIterator& requires BidirectionalIterator<It>
        {
            --Current;
            return *this;
        }

        constexpr auto operator--(int) noexcept -> BasicConstIterator requires BidirectionalIterator<It>
        {
            auto Temp = Current;
            --*this;
            return Temp;
        }

        // Random-Access Arithmetic
        constexpr auto operator+=(IterDifference_T<It> N) noexcept -> BasicConstIterator& requires RandomAccessIterator<
            It>
        {
            Current += N;
            return *this;
        }

        constexpr auto operator-=(IterDifference_T<It> N) noexcept -> BasicConstIterator& requires RandomAccessIterator<
            It>
        {
            Current -= N;
            return *this;
        }

        friend constexpr auto operator+(BasicConstIterator Iterator,
                                        IterDifference_T<It> N) noexcept -> BasicConstIterator requires
            RandomAccessIterator<It>
        {
            return Iterator += N;
        }

        friend constexpr auto operator+(IterDifference_T<It> N,
                                        BasicConstIterator Iterator) noexcept -> BasicConstIterator requires
            RandomAccessIterator<It>
        {
            return Iterator += N;
        }

        friend constexpr auto operator-(BasicConstIterator Iterator,
                                        IterDifference_T<It> N) noexcept -> BasicConstIterator requires
            RandomAccessIterator<It>
        {
            return Iterator -= N;
        }

        friend constexpr auto operator-(IterDifference_T<It> N,
                                        BasicConstIterator Iterator) noexcept -> BasicConstIterator requires
            RandomAccessIterator<It>
        {
            return Iterator -= N;
        }

        // Note: Keeping operator- constrained on SizedSentinelFor<It, It> allows
        // IteratorTraits to infer DifferenceType automatically from (a - b).

        friend constexpr auto operator-(const BasicConstIterator& A,
                                        BasicConstIterator& B) noexcept -> IterDifference_T<It> requires
            SizedSentinelFor<It, It>
        {
            return A.Current - B.Current;
        }

        // Comparisons (Supports both BasicConstIterator and Sentinels)
        template<SentinelFor<It> Sent>
        friend constexpr auto operator==(const BasicConstIterator& A, const BasicConstIterator& B) noexcept
        {
            return A.Current == B.Current;
        }

        template<SentinelFor<It> Sent>
        friend constexpr auto operator<=>(const BasicConstIterator& A, const BasicConstIterator& B) noexcept
        {
            return A.Current <=> B.Current;
        }

    private:
        It Current {};
    };

    namespace Detail
    {
        template<typename Ref>
        constexpr auto AsConstReference(Ref& R) noexcept -> RemoveReference_T<Ref>&
        {
            return R;
        }

        struct CBeginFn
        {
            template<typename T, size_t N>
            constexpr auto operator()(const T (* Arr)[N]) const noexcept -> const T *
            {
                return Arr;
            }

            template<Range R>
                requires requires(const RemoveReference_T<R>& Cr) { Cr.cbegin(); }
            constexpr auto operator()(R& InRange) const noexcept
            {
                using ConstR = const RemoveReference_T<R> &;
                if constexpr (ConstantRange<ConstR>)
                {
                    return AsConstReference<ConstR>(InRange).begin();
                }
                return MakeConstIterator(AsConstReference(InRange).begin());
            }
        };

        struct CEndFn
        {
            template<typename T, size_t N>
            constexpr auto operator()(const T (* Arr)[N]) const noexcept -> const T *
            {
                return Arr + N;
            }

            template<Range R>
                requires requires(const RemoveReference_T<R>& Cr) { Cr.cend(); }
            constexpr auto operator()(R& InRange) const noexcept
            {
                using ConstR = const RemoveReference_T<R> &;
                if constexpr (ConstantRange<ConstR>)
                {
                    return AsConstReference<ConstR>(InRange).end();
                }
                else
                {
                    auto EndIt = AsConstReference<ConstR>(InRange).end();
                    if constexpr (InputIterator<decltype(EndIt)>)
                    {
                        return MakeConstIterator(EndIt);
                    }
                    return EndIt; // Leave sentinels (DefaultSentinel_T) untouched
                }
            }
        };


        struct BeginFn
        {
            template<typename T, size_t N>
            constexpr auto operator()(const T (* Arr)[N]) const noexcept -> const T *
            {
                return Arr;
            }

            template<Range R>
                requires requires(R& InRange) { InRange.begin(); }
            constexpr auto operator()(R& InRange) const noexcept
            {
                return InRange.begin();
            }
        };

        struct EndFn
        {
            template<typename T, size_t N>
            constexpr auto operator()(const T (* Arr)[N]) const noexcept -> const T *
            {
                return Arr + N;
            }

            template<Range R>
                requires requires(R& InRange) { InRange.end(); }
            constexpr auto operator()(R& InRange) const noexcept
            {
                return InRange.end();
            }
        };
    }


    // This allows for C containers to work too.
    export inline constexpr Detail::BeginFn Begin;
    export inline constexpr Detail::EndFn End;

    export inline constexpr Detail::CBeginFn CBegin;
    export inline constexpr Detail::CEndFn CEnd;


    // Smart Alias & Factory (avoids double-wrapping an already-const iterator)
    export template<InputIterator It>
    using ConstIterator = Conditional_T<ConstantIterator<It>, It, BasicConstIterator<It> >;


    export template<InputIterator Iterator>
    constexpr ConstIterator<Iterator> MakeConstIterator(ConstIterator<Iterator> It)
    {
        if constexpr (ConstantIterator<Iterator>)
        {
            return It;
        }
        return BasicConstIterator<Iterator>(Move(It));
    }


}
