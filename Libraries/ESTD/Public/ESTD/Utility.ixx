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
    concept ConstExprParam = requires { typename ConstantWrapper<TP::value>; };

    struct CWOperators
    {
        template<ConstExprParam TP>
        friend constexpr auto operator+(TP) noexcept -> ConstantWrapper<+TP::value>
        {
            return {};
        }

        template<ConstExprParam TP>
        friend constexpr auto operator-(TP) noexcept -> ConstantWrapper<-TP::value>
        {
            return {};
        }

        template<ConstExprParam TP>
        friend constexpr auto operator*(TP) noexcept -> ConstantWrapper<*TP::value>
        {
            return {};
        }

        template<ConstExprParam TP>
        friend constexpr auto operator compl(TP) noexcept -> ConstantWrapper<compl TP::value>
        {
            return {};
        }

        template<ConstExprParam TP>
        friend constexpr auto operator not(TP) noexcept -> ConstantWrapper<not TP::value>
        {
            return {};
        }

        template<ConstExprParam TP>
        friend constexpr auto operator bitand(TP) noexcept -> ConstantWrapper<bitand TP::value>
        {
            return {};
        }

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
            requires(not ConstructibleFrom<bool, decltype(Left::value)> or
                     not ConstructibleFrom<bool, decltype(Right::value)>)
        friend constexpr auto operator and(Left, Right) noexcept -> ConstantWrapper<Left::value and Right::value>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
            requires(not ConstructibleFrom<bool, decltype(Left::value)> or
                     not ConstructibleFrom<bool, decltype(Right::value)>)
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
                friend constexpr auto operator<(Left, Right) noexcept -> ConstantWrapper < Left::value<Right::value>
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
        friend constexpr auto operator->*(Left, Right) noexcept -> ConstantWrapper<Left::value->*Right::value>
        {
            return {};
        }

        template<ConstExprParam Left>
        friend constexpr auto operator++(this Left) noexcept -> ConstantWrapper<++Left::value>
        {
            return {};
        }

        template<ConstExprParam Left>
        friend constexpr auto operator++(this Left, auto) noexcept -> ConstantWrapper<Left::value++>
        {
            return {};
        }

        template<ConstExprParam Left>
        friend constexpr auto operator--(Left) noexcept -> ConstantWrapper<--Left::value>
        {
            return {};
        }

        template<ConstExprParam Left>
        friend constexpr auto operator--(this Left, auto) noexcept -> ConstantWrapper<Left::value-->
        {
            return {};
        }

        template<ConstExprParam Tp, ConstExprParam Right>
        friend constexpr auto operator+=(this Tp, Right) noexcept -> ConstantWrapper<(Tp::value += Right::value)>
        {
            return {};
        }

        template<ConstExprParam Tp, ConstExprParam Right>
        friend constexpr auto operator-=(this Tp, Right) noexcept -> ConstantWrapper<(Tp::value -= Right::value)>
        {
            return {};
        }

        template<ConstExprParam Tp, ConstExprParam Right>
        friend constexpr auto operator*=(this Tp, Right) noexcept -> ConstantWrapper<(Tp::value *= Right::value)>
        {
            return {};
        }

        template<ConstExprParam Tp, ConstExprParam Right>
        friend constexpr auto operator/=(this Tp, Right) noexcept -> ConstantWrapper<(Tp::value /= Right::value)>
        {
            return {};
        }

        template<ConstExprParam Tp, ConstExprParam Right>
        friend constexpr auto operator and_eq(Tp, Right) noexcept -> ConstantWrapper<(Tp::value and_eq Right::value)>
        {
            return {};
        }

        template<ConstExprParam Tp, ConstExprParam Right>
        friend constexpr auto operator or_eq(this Tp, Right) noexcept -> ConstantWrapper<(Tp::value or_eq Right::value)>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator xor_eq(Left, Right) noexcept
                -> ConstantWrapper<(Left::value xor_eq Right::value)>
        {
            return {};
        }

        template<ConstExprParam Tp, ConstExprParam Right>
        constexpr auto operator%=(this Tp, Right) noexcept -> ConstantWrapper<(Tp::value %= Right::value)>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator>>=(Left, Right) noexcept -> ConstantWrapper<(Left::value >>= Right::value)>
        {
            return {};
        }

        template<ConstExprParam Left, ConstExprParam Right>
        friend constexpr auto operator<<=(Left, Right) noexcept -> ConstantWrapper<(Left::value <= Right::value)>
        {
            return {};
        }
    };
} // namespace ESTD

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

    // TODO: Implement the callable operators for constant wrapper.
    //  TODO: Implement Expected and Optional.

    template<Integral T, T... Is>
    struct IntegerSequence
    {
        using ValueType = T;
        using value_type = ValueType;

        static constexpr T Values[sizeof...(Is) > 0 ? sizeof...(Is) : 1] = {Is...};

        static constexpr auto Size() noexcept -> size_t
        {
            return sizeof...(Is);
        }

        template<size_t Index>
        static consteval auto get() noexcept -> T
        {
            constexpr T LocalValues[] = {Is..., T{}};
            return LocalValues[Index];
        }
    };

    template<Integral T, size_t N>
    using MakeIntegerSequence = IntegerSequence<T, __integer_pack(N)...>;

    template<size_t... Is>
    using IndexSequence = IntegerSequence<size_t, Is...>;

    template<size_t N>
    using MakeIndexSequence = MakeIntegerSequence<size_t, N>;


    template<typename T>
    constexpr auto ToUnderlyingType(T Value) noexcept -> UnderlyingType_T<RemoveCVRef_T<T>>
    {
        return static_cast<UnderlyingType_T<RemoveCVRef_T<T>>>(Value);
    }

} // namespace ESTD
// Enable C++26 'template for' destructured expansion over IndexSequence:
// namespace std
// {
//     template<typename T>
//     struct tuple_size;
//
//     template<ESTD::size_t... Is>
//     struct tuple_size<ESTD::IndexSequence<Is...>>
//     {
//         static constexpr ESTD::size_t value = sizeof...(Is);
//     };
//
//     template <ESTD::size_t I, typename T>
//     struct tuple_element;
//
//     template <ESTD::size_t I, ESTD::size_t... Is>
//     struct tuple_element<I, ESTD::IndexSequence<Is...>>
//     {
//         using type = ESTD::size_t;
//     };
//
// }

// Enable C++26 'template for' destructured expansion over IntegerSequence / IndexSequence:
export namespace std
{
    template<typename T>
    struct tuple_size;

    template<ESTD::Integral T, T... Is>
    struct tuple_size<ESTD::IntegerSequence<T, Is...>>
    {
        static constexpr ESTD::size_t value = sizeof...(Is);
    };

    template<ESTD::size_t I, typename T>
    struct tuple_element;

    template<ESTD::size_t I, ESTD::Integral T, T... Is>
    struct tuple_element<I, ESTD::IntegerSequence<T, Is...>>
    {
        using type = T;
    };
} // namespace std
