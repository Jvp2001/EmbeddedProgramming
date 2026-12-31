//
// Created by mirror on 29/12/2026.
//

export module ESTD:Ratio;
import :BaseTypes;
import :TypeTraits;
import :Concepts;
namespace ESTD
{
    consteval auto GreatestCommonDivisor(int64 A, int64 B) -> int64
    {
        if (B == 0)
        {
            return A < 0 ? -A : A;

        }
        return GreatestCommonDivisor(B, A % B);
    }
}
export namespace ESTD
{
    template <int64 Num, int64 Den = 1>
    requires (Den > 0)
    struct Ratio
    {
        static constexpr int64 Numerator = Num;
        static constexpr int64 Denominator = Den;

    };

    template <typename R>
    concept RatioLike = requires
    {
        { R::Numerator } -> SameAs<int64>;
        { R::Denominator } -> SameAs<int64>;
    };

    template <RatioLike A, RatioLike B>
    requires (B::Numerator > 0)
    struct RatioDivideImpl
    {
        static constexpr int64 G1 = GreatestCommonDivisor(A::Numerator, B::Numerator);
        static constexpr int64 G2 = GreatestCommonDivisor(A::Denominator, B::Denominator);

        using Type = Ratio<A::Numerator / G1 * (B::Denominator / G2),
        A::Denominator / G2 * (B::Numerator / G1)>;
    };

    template <RatioLike A, RatioLike B>
    using RatioDivide = RatioDivideImpl<A, B>::Type;

    using Micro = Ratio<1, 1'000'000>;
    using Milli = Ratio<1, 1'000>;
}
