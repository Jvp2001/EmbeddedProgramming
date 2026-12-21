//
// Created by mirror on 16/12/2026.
//

export module ESTD:Utility;
import :TypeTraits;
import :Concepts;

namespace ESTD
{
    export template<auto V, typename VType = RemoveCVRef_T<decltype(V)>>
    struct ConstantWrapper;

    template<typename TP>
    concept ConstExprParam = requires
    {
        typename ConstantWrapper<TP::value>;
    };

    struct CWOperators
    {
        template<ConstExprParam TP>
        friend constexpr auto operator+(TP) noexcept -> ConstantWrapper<+TP::value> { return {}; }

        template<ConstExprParam TP>
        friend constexpr auto operator-(TP) noexcept -> ConstantWrapper<-TP::value> { return {}; }

        template<ConstExprParam TP>
        friend constexpr auto operator*(TP) noexcept -> ConstantWrapper<*TP::value> { return {}; }

        template<ConstExprParam TP>
        friend constexpr auto operator compl(TP) noexcept -> ConstantWrapper<compl TP::value> { return {}; }

        template<ConstExprParam TP>
        friend constexpr auto operator not(TP) noexcept -> ConstantWrapper<not TP::value> { return {}; }

        template<ConstExprParam TP>
        friend constexpr auto operator bitand(TP) noexcept -> ConstantWrapper<bitand TP::value> { return {}; }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator+(Left, Right) noexcept -> ConstantWrapper<Left::value + Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator-(Left, Right) noexcept -> ConstantWrapper<Left::value - Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator*(Left, Right) noexcept -> ConstantWrapper<Left::value * Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator/(Left, Right) noexcept -> ConstantWrapper<Left::value / Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator bitand(Left, Right) noexcept -> ConstantWrapper<Left::value bitand Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator bitor(Left, Right) noexcept -> ConstantWrapper<Left::value bitor Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator xor(Left, Right) noexcept -> ConstantWrapper<Left::value ^ Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator<<(Left, Right) noexcept -> ConstantWrapper<Left::value << Right::value>
        {
            return {};
        }


        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator>>(Left, Right) noexcept -> ConstantWrapper<(Left::value >> Right::value)>
        {
            return {};
        }


        template<ConstExprParam Left, ConstExprParam Right>
            requires (not ConstructibleFrom<bool, decltype(Left::value)> or not ConstructibleFrom<bool, decltype(
                         Right::value)>)
        friend constexpr auto operator and(Left, Right) noexcept -> ConstantWrapper<Left::value and Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
            requires (not ConstructibleFrom<bool, decltype(Left::value)> or not ConstructibleFrom<bool, decltype(
                         Right::value)>)
        friend constexpr auto operator or(Left, Right) noexcept -> ConstantWrapper<Left::value or Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator<=>(Left, Right) noexcept -> ConstantWrapper<Left::value <=> Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator<(Left, Right) noexcept -> ConstantWrapper<Left::value < Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator<=(Left, Right) noexcept -> ConstantWrapper<Left::value <= Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator not_eq(Left, Right) noexcept -> ConstantWrapper<Left::value not_eq Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator==(Left, Right) noexcept -> ConstantWrapper<Left::value == Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator>(Left, Right) noexcept -> ConstantWrapper<(Left::value > Right::value)>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator>=(Left, Right) noexcept -> ConstantWrapper<Left::value >= Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator,(Left, Right) noexcept -> ConstantWrapper<Left::value >= Right::value>;

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator ->*(Left, Right) noexcept -> ConstantWrapper<Left::value->*Right::value>
        {
            return {};
        }

        template<ConstExprParam Left>
        friend constexpr auto operator++(this Left) noexcept -> ConstantWrapper<++Left::value> { return {}; }

        template<ConstExprParam Left>
        friend constexpr auto operator++(this Left, auto) noexcept -> ConstantWrapper<Left::value++> { return {}; }

        template<ConstExprParam Left>
        friend constexpr auto operator--(Left) noexcept -> ConstantWrapper<--Left::value> { return {}; }

        template<ConstExprParam Left>
        friend constexpr auto operator--(this Left, auto) noexcept -> ConstantWrapper<Left::value--> { return {}; }

        template<ConstExprParam Tp, ConstExprParam Right>
        friend constexpr auto operator +=(this Tp, Right) noexcept -> ConstantWrapper<(Tp::value += Right::value)>
        {
            return {};
        }

        template<ConstExprParam Tp, ConstExprParam Right>
        friend constexpr auto operator -=(this Tp, Right) noexcept -> ConstantWrapper<(Tp::value -= Right::value)>
        {
            return {};
        }

        template<ConstExprParam Tp, ConstExprParam Right>
        friend constexpr auto operator *=(this Tp, Right) noexcept -> ConstantWrapper<(Tp::value *= Right::value)>
        {
            return {};
        }

        template<ConstExprParam Tp, ConstExprParam Right>
        friend constexpr auto operator /=(this Tp, Right) noexcept -> ConstantWrapper<(Tp::value /= Right::value)>
        {
            return {};
        }

        template<ConstExprParam Tp, ConstExprParam Right>
        friend constexpr auto operator and_eq(
            Tp, Right) noexcept -> ConstantWrapper<(Tp::value and_eq Right::value)> { return {}; }

        template<ConstExprParam Tp, ConstExprParam Right>
        friend constexpr auto operator or_eq(this Tp, Right) noexcept -> ConstantWrapper<(Tp::value or_eq Right::value)>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator xor_eq(
            Left, Right) noexcept -> ConstantWrapper<(Left::value xor_eq Right::value)> { return {}; }

        template<ConstExprParam Tp, ConstExprParam Right>
        constexpr auto operator %=(this Tp, Right) noexcept -> ConstantWrapper<(Tp::value %= Right::value)>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator >>=(Left, Right) noexcept -> ConstantWrapper<(Left::value >>= Right::value)>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator <<=(Left, Right) noexcept -> ConstantWrapper<(Left::value <= Right::value)>
        {
            return {};
        }

    };
}

export namespace ESTD
{
    // template<auto V, typename Fn>
    // requires SameAs<decltype(V), Fn>
    // struct ConstantWrapper : CWOperators, WithTypedValue<ConstantWrapper<V, Fn>, V>
    // {
    //
    //     //TODO: Add invocation code later.
    //
    //     template <typename... Arguments>
    //     constexpr auto operator()()
    //
    // };

    // template <typename>
    // constexpr auto IsConstantWrapper_V {};
    //

    //TODO: implement forward and move, in move module.
    //TODO: Implement the callable operators for constant wrapper.
    //TODO Implement Compile time string.
    // TODO: Finish up numeric limits.
    // TODO: Implement Expected and Optional.


    template <Integral T, T...Is>
    struct IntegerSequence
    {
        using ValueType = T;
        using value_type = ValueType;

        constexpr auto Size() -> size_t { return sizeof...(Is); }

    };
    template <Integral T, size_t N>
    using MakeIntegerSequence = IntegerSequence<T, __integer_pack(N)...>;

    template <size_t... Is>
    using IndexSequence = IntegerSequence<size_t, Is...>;

    template <size_t N>
    using MakeIndexSequence = MakeIntegerSequence<size_t, N>;






}
