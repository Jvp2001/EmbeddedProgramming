//
// Created by mirror on 16/12/2026.
//

export module ESTD:Iterators;
import :BaseTypes;
import :TypeTraits;
import :Concepts;
import :Move;


namespace ESTD
{
    struct InputIteratorTag
    {
    };

    struct OutputIteratorTag
    {
    };

    struct ForwardIteratorTag : InputIteratorTag
    {
    };

    struct BidirectionalIteratorTag : ForwardIteratorTag
    {
    };

    struct RandomAccessIteratorTag : BidirectionalIteratorTag
    {
    };

    struct ContiguousIteratorTag : RandomAccessIteratorTag
    {
    };

    export template<typename It>
    struct IteratorTraits
    {
        using IteratorCategory = It::IteratorCategory;
        using iterator_category = IteratorCategory;
        using ValueType = It::ValueType;
        using value_type = ValueType;
        using DifferenceType = It::DifferenceType;
        using difference_type = DifferenceType;
        using Reference = It::Reference;
        using reference = Reference;
        using ConstReference = It::ConstReference;
        using const_reference = ConstReference;
    };

    // Export the pointer specialization and include snake_case aliases
    template<typename T>
    struct IteratorTraits<T*>
    {
        using IteratorCategory = ContiguousIteratorTag;
        using iterator_category = ContiguousIteratorTag;
        using IteratorConcept = IteratorCategory;
        using ValueType = RemoveCV_T<T>;
        using value_type = ValueType;
        using DifferenceType = ptrdiff_t;
        using difference_type = DifferenceType;
        using Pointer = T*;
        using pointer = Pointer;
        using Reference = T&;
        using reference = Reference;
    };


    export template<typename It>
    using IterValue_T = IteratorTraits<It>::ValueType;
    export template<typename It>
    using IterReference_T = decltype(*declval<It&>());

    export template<typename It>
    using IterDifference_T = IteratorTraits<RemoveCV_T<It>>::DifferenceType;

    // Fallback to IteratorCategory, helper for getting the IteratorConcept.
    export template<typename It>
    struct IterConceptImpl : WithType<typename IteratorTraits<It>::IteratorCategory>
    {
    };

    template<typename It>
        requires requires { typename IteratorTraits<It>::IteratorConcept; }
    struct IterConceptImpl<It> : WithType<typename IteratorTraits<It>::IteratorConcept>
    {
    };

    export template<typename It>
    using IterConcept = IterConceptImpl<RemoveCV_T<It>>::Type;

    // Sentinel types allow the (allows end() to be a lightweight marker type!)
    export struct DefaultSentinel_T
    {
    };

    export constexpr DefaultSentinel_T DefaultSentinel{};


    // Core iterator concept hierarchy.
    export template<typename It>
    concept WeaklyIncrementable = requires(It I)
    {
        typename IterDifference_T<It>;
        {
            ++I
        } -> SameAs<It&>;
        I++;
    };

    export template<typename It>
    concept InputOrOutputIterator = WeaklyIncrementable<It> and Dereferenceable<It>;

    export template<typename It>
    concept InputIterator = InputOrOutputIterator<It> and BaseOf<InputIteratorTag, IterConcept<It>> and requires(It I)
    {
        typename IterValue_T<It>;
        typename IterReference_T<It>;
    };

    export template<typename It, typename Type>
    concept OutputIterator = InputOrOutputIterator<It>

                             and requires(It I, Type&& T) { *I++ = static_cast<Type&&>(T); };

    export template<typename It>
    concept ForwardIterator = InputIterator<It> and DefaultConstructible<It> and

                              requires(const It A, const It B)
                              {
                                  {
                                      A == B
                                  } -> SameAs<bool>;
                                  {
                                      ++Declval<It&>()
                                  } -> SameAs<It&>;
                                  {
                                      Declval<It&>()++
                                  } -> SameAs<It>;
                              };

    export template<typename It>
    concept BidirectionalIterator = ForwardIterator<It> and BaseOf<BidirectionalIteratorTag, IterConcept<It>> and

                                    requires(const It I)
                                    {
                                        {
                                            --I
                                        } -> SameAs<It&>;
                                        {
                                            I--
                                        } -> SameAs<It>;
                                    };


    export template<typename It>
    concept RandomAccessIterator = BidirectionalIterator<It> and BaseOf<RandomAccessIteratorTag, IterConcept<It>> and

                                   requires(It I, It J, const IterDifference_T<It> N)
                                   {
                                       {
                                           I += N
                                       } -> SameAs<It&>;
                                       {
                                           J + N
                                       } -> SameAs<It>;
                                       {
                                           I -= N
                                       } -> SameAs<It>;
                                       {
                                           J + N
                                       } -> SameAs<It>;
                                       {
                                           I -= N
                                       } -> SameAs<It&>;
                                       {
                                           J - N
                                       } -> SameAs<It>;
                                       {
                                           J - J
                                       } -> SameAs<IterDifference_T<It>>;
                                       {
                                           J[N]
                                       } -> SameAs<IterReference_T<It>>;
                                       {
                                           J < J
                                       } -> SameAs<IterDifference_T<It>>;
                                   };

    export template<typename It>
    concept ContiguousIterator =
            RandomAccessIterator<It> and BaseOf<ContiguousIteratorTag, IterConcept<It>> and LValueReference<It>;


    namespace Ranges
    {
        // Special std like functions are kept lowercase.
        template<typename It>
        concept Range = requires(It I)
        {
            Begin(I);
            End(I);
        };


        export template<typename R>
        using Iterator_T = decltype(Declval<R&>().begin());

        export template<typename R>
        using Sentinel_T = decltype(Declval<R&>().end());

        // These infer ValueType, Reference and DifferenceType using the IteratorTraits.
        export template<typename R>
        using RangeValue_T = IterValue_T<Iterator_T<RemoveReference_T<R>>>;

        export template<typename R>
        using RangeReference_T = IterReference_T<Iterator_T<R>>;
        export template<typename R>
        using RangeDifference_T = IterDifference_T<Iterator_T<R>>;

        // Infer the SizeType from
        export template<typename R>
        using RangeSize_T = decltype(Declval<R&>().size());


        export template<typename TR>
        concept SizedRange = Range<TR>

                                     and requires(TR& Range) { Range.size(); }

                             or requires(TR& Range) { Range.Size(); };
        export template<typename TR>
        concept ContiguousRange = Range<TR> and ContiguousIterator<Iterator_T<TR>> and

                                  requires(TR& Range)
                                  {
                                      {
                                          Range.data()
                                      } -> SameAs<AddPointer_T<RangeReference_T<TR>>>;
                                  };


        export template<typename Sentinel, typename Iterator>
        constexpr inline bool DisableSizedSentinelFor = false;

        export template<typename Sentinel, typename Iterator>
        concept SizedSentinelFor = SentinelFor<Sentinel, Iterator> and
                                   not DisableSizedSentinelFor<RemoveCV_T<Sentinel>, RemoveCV_T<Iterator>> and

                                   requires(const Iterator& I, const Sentinel& S)
                                   {
                                       {
                                           S - I
                                       } -> SameAs<IterDifference_T<Iterator>>;
                                       {
                                           I - S
                                       } -> SameAs<IterDifference_T<Iterator>>;
                                   };

        export template<typename T>
        concept InputRange = Range<T> and InputIterator<Iterator_T<T>>;
    } // namespace Ranges

    using namespace Ranges;
} // namespace ESTD
