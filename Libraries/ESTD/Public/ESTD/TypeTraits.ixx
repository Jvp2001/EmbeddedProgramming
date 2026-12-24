//
// Created by mirror on 16/12/2026.
//

export module ESTD:TypeTraits;
import :BaseTypes;


export namespace ESTD
{
    template<typename T>
    struct WithType
    {
        using Type = T;
        using type = Type;
    };

    template<auto V>
    struct WithValue : WithType<decltype(V)>
    {
        static constexpr auto value = V;
        static constexpr auto Value = V;
        using ValueType = decltype(Value);
        using value_type = decltype(Value);
        constexpr operator ValueType() const noexcept { return Value; }
        constexpr ValueType operator()() const noexcept { return Value; }
    };

    // Explicit ValueType variant (when you want to force the exact type. For example, for 0 to be of type uint32_t).
    template<typename T, T V>
    struct WithTypedValue : WithType<T>, WithValue<V>
    {
    };


    template<typename T>
    struct RemoveConst : WithType<T>
    {
    };

    template<typename T>
    struct RemoveConst<T const> : RemoveConst<T>
    {
    };

    template<typename T>
    struct RemoveCV : WithType<__remove_cv(T)>
    {
    };

    template<typename T>
    using RemoveCV_T = RemoveCV<T>::Type;

    template<typename T>
    struct RemoveCVRef : WithType<__remove_cvref(T)>
    {
    };

    template<typename T>
    using RemoveCVRef_T = RemoveCVRef<T>::Type;

    template<bool B>
    using BoolConstant = WithValue<B>;
    using TrueType = BoolConstant<true>;
    using FalseType = BoolConstant<false>;

    template<typename T, typename U>
    struct IsSame : WithValue<__is_same(T, U)>
    {
    };

    template<typename T, typename U>
    constexpr bool IsSame_V = IsSame<T, U>::Value;

    template<typename T>
    struct IsVoid : BoolConstant<IsSame_V<RemoveCV_T<T>, void>>
    {
    };

    template<typename...>
    struct Conjunction : TrueType
    {
    };

    template<typename B1>
    struct Conjunction<B1> : B1
    {
    };


    template<typename B>
    struct Negation : WithValue<not bool{B::value}>
    {
    };


    template<typename...>
    struct Disjunction : FalseType
    {
    };
} // namespace ESTD


namespace ESTD
{
    template<bool>
    struct FastConditional
    {
        template<typename T, typename>
        using Type = T;
    };

    template<>
    struct FastConditional<false>
    {
        template<typename, typename F>
        using Type = F;
    };

    template<bool B, typename True, typename False>
    using FastConditional_T = FastConditional<B>::template Type<True, False>;

    template<typename T, typename... Args>
    using IsConstructibleImpl = BoolConstant<__is_constructible(T, Args...)>;

    template<typename T>
    struct AddLValueReference : WithType<T&>
    // WithType<FastConditional_T<IsSame_V<RemoveCVRef_T<T>, RemoveCVRef_T<T>>, T, T&>>
    {
    };

    template<typename T>
    using AddLValueReference_T = AddLValueReference<T>::Type;

    template<typename T>
    struct AddRValueReference : WithType<T&&>
    // WithType<FastConditional_T<IsSame_V<RemoveCVRef_T<T>, RemoveCVRef_T<T>>, T, T&&>>
    {
    };

    template<typename T>
    using AddRValueReference_T = AddRValueReference<T>::Type;
} // namespace ESTD


export namespace ESTD
{
    template<typename T, typename... Args>
    struct IsConstructible : IsConstructibleImpl<T, Args...>
    {
    };

    template<typename T, typename... Args>
    inline constexpr bool IsConstructible_V = __is_constructible(T, Args...);


    template<typename T, typename... Args>
    struct IsMoveConstructible : IsConstructibleImpl<AddRValueReference_T<T>, Args...>
    {
    };

    template<typename T, typename... Args>
    using IsMoveConstructible_T = IsMoveConstructible<T, Args...>::Type;

    template<typename T, typename... Args>
    constexpr auto IsMoveConstructible_V = IsMoveConstructible<AddRValueReference_T<T>, Args...>::Value;

    template<typename T, typename... Args>
    struct IsCopyConstructible : IsConstructibleImpl<AddLValueReference_T<T>, Args...>
    {
    };

    template<typename T, typename... Args>
    using IsCopyConstructible_T = IsCopyConstructible<T, Args...>::Type;

    template<typename T, typename... Args>
    constexpr auto IsCopyConstructible_V = IsCopyConstructible<T, Args...>::Value;

    template<typename From, typename To>
    struct IsConvertibleTo : BoolConstant<__is_convertible(From, To)>
    {
    };

    template<typename From, typename To>
    constexpr bool IsConvertibleTo_V = IsCopyConstructible<From, To>::Value;

    template<typename From, typename To>
    struct IsAssignable : BoolConstant<__is_assignable(From, To)>
    {
    };

    template<typename From, typename To>
    constexpr bool IsAssignable_V = IsAssignable<From, To>::Value;

    template<typename From, typename To>
    struct IsMoveAssignable : BoolConstant<Conjunction<IsAssignable<From, To>>::Value>

    {
    };

    template<typename T>
    struct Not : BoolConstant<not bool{T::value}>
    {
    };


    template<typename T>
    using IsVoid_V = IsVoid<T>::Value;


    template<bool, typename T = void>
    struct EnableIf
    {
    };

    template<typename T>
    struct EnableIf<true, T> : WithType<EnableIf<true, T>>
    {
    };

    template<typename T>
    struct EnableIf<false, T> : WithType<EnableIf<false, T>>
    {
    };


    template<bool Cond, typename T = void>
    using EnableIf_T = EnableIf<EnableIf<Cond, T>::Value>::Type;

    template<bool Cond, typename True, typename False>
    struct Conditional : WithType<FastConditional_T<Cond, True, False>>
    {
    };


    template<bool B, typename True, typename False>
    using Conditional_T = FastConditional_T<B, True, False>;


    template<typename B1, typename... Bn>
    struct Conjunction<B1, Bn...> : FastConditional_T<bool{B1::Value}, Conjunction<Bn...>, B1>
    {
    };

    template<typename... Bn>
    constexpr auto Conjunction_V = Conjunction<Bn...>::Value;


    template<typename B1, typename... Bn>
    struct Disjunction<B1, Bn...> : Negation<Conjunction<B1, Bn...>>
    {
    };

    template<typename... Bn>
    constexpr auto Disjunction_V = Disjunction<Bn...>::Value;


    template<typename T>
    struct IsTriviallyCopyable : WithValue<__is_trivially_copyable(T)>
    {
    };

    template<typename T>
    constexpr auto IsTriviallyCopyable_V = IsTriviallyCopyable<T>::Value;


    template<typename T>
    auto declval() noexcept -> AddRValueReference_T<T>
    {
        static_assert(false, "declval not allowed in evaluated context!");
    }

    template<typename T>
    auto Declval() noexcept -> AddRValueReference_T<T>
    {
        return declval<T>();
    }

    template<typename Base, typename Child>
    struct IsBaseOf : BoolConstant<__is_base_of(Base, Child)>
    {
    };

    template<typename Base, typename Child>
    constexpr bool IsBaseOf_V = IsBaseOf<Base, Child>::Value;


    template<typename Fn, typename... Args>
    struct IsInvocable : BoolConstant<__is_invocable(Fn, Args...)>
    {
    };

    template<typename Fn, typename... Args>
    constexpr bool IsInvocable_V = IsInvocable<Fn, Args...>::Value;

    template<typename Fn, typename... Args>
    struct IsNoThrowInvocable : BoolConstant<__is_nothrow_invocable(Fn, Args...)>
    {
    };

    template<typename Fn, typename... Args>
    constexpr bool IsNoThrowInvocable_V = IsNoThrowInvocable<Fn, Args...>::Value;


    template<typename>
    struct IsLValueReference : FalseType
    {
    };

    template<typename T>
    struct IsLValueReference<T&> : TrueType
    {
    };

    template<typename T>
    constexpr bool IsLValueReference_V = IsLValueReference<T>::Value;

    template<typename>
    struct IsRValueReference : FalseType
    {
    };

    template<typename T>
    struct IsRValueReference<T&&> : TrueType
    {
    };

    template<typename T>
    constexpr bool IsRValueReference_V = IsRValueReference<T>::Value;


    template<typename T>
    struct IsDefaultConstructible : BoolConstant<__is_constructible(T)>
    {
    };

    template<typename T>
    constexpr bool IsDefaultConstructible_V = IsDefaultConstructible<T>::Value;


    template<typename T>
    struct IsDestructible : BoolConstant<__is_destructible(T)>
    {
    };

    template<typename T>
    constexpr bool IsDestructible_V = IsDestructible<T>::Value;

    template<typename T>
    struct IsNoThrowDestructible : BoolConstant<__is_nothrow_destructible(T)>
    {
    };

    template<typename T>
    constexpr bool IsNoThrowDestructible_V = IsNoThrowDestructible<T>::Value;


    template<typename T>
    struct IsTriviallyConstructible : BoolConstant<__is_trivially_constructible(T)>
    {
    };

    template<typename T>
    constexpr bool IsTriviallyConstructible_V = IsTriviallyConstructible<T>::Value;


    template<typename T>
    struct IsTriviallyDestructible : BoolConstant<__is_trivially_destructible(T)>
    {
    };

    template<typename T>
    constexpr bool IsTriviallyDestructible_V = IsTriviallyDestructible<T>::Value;

    template<typename T, typename... Args>
    struct IsNoThrowConstructible : BoolConstant<__is_nothrow_constructible(T, Args...)>
    {
    };

    template<typename T>
    constexpr bool IsNoThrowConstructible_V = IsNoThrowConstructible<T>::Value;

    template<typename T, typename... Args>
    struct IsNoThrowMoveConstructible : IsNoThrowConstructible<T, AddRValueReference_T<T>, Args...>
    {
    };

    template<typename T>
    constexpr bool IsNoThrowMoveConstructible_V = IsNoThrowMoveConstructible<T>::Value;


    template<typename T>
    struct IsTriviallyMovable : BoolConstant<IsTriviallyConstructible_V<T&&>>
    {
    };

    template<typename T>
    constexpr bool IsTriviallyMovable_V = IsTriviallyMovable<T>::Value;


    template<typename T>
    struct IsObject : BoolConstant<__is_object(T)>
    {
    };

    template<typename T>
    constexpr bool IsObject_V = IsObject<T>::Value;


    template<typename T>
    struct AddPointer : WithType<T*>
    {
    };

    template<typename T>
    using AddPointer_T = AddPointer<T>::Type;


    template<typename T>
    struct IsPointer : BoolConstant<__is_pointer(T)>
    {
    };

    template<typename T>
    constexpr bool IsPointer_V = IsPointer<T>::Value;

    template<typename T>
    struct RemoveReference : WithType<__remove_reference(T)>
    {
    };

    template<typename T>
    using RemoveReference_T = RemoveReference<T>::Type;

    namespace Detail
    {
        template<typename T, typename...>
        using First_T = T;


        // These are deliberately not defined.
        template<typename... Bn>
        auto OrFn(int) -> First_T<FalseType, EnableIf_T<Not<Bn>::Value>...>;

        template<typename... Bn>
        auto OrFn(...) -> TrueType;

        template<typename... Bn>
        auto AndFn(int) -> First_T<TrueType, EnableIf_T<bool{Bn::Value}>...>;

        template<typename... Bn>
        auto AndFn(...) -> FalseType;
    } // namespace Detail

    // Like C++17 std::dis/conjunction, but usable in C++11 and resolves
    // to either TrueType or FalseType which allows for a more efficient
    // implementation that avoids recursive class template instantiation.
    template<typename... Bn>
    struct Or : decltype(Detail::OrFn<Bn...>(0))
    {
    };

    template<typename... Bn>
    struct And : decltype(Detail::AndFn<Bn...>(0))
    {
    };


    template<typename T, typename CVT = RemoveCV_T<T>>
     struct IsIntegral : BoolConstant<
     IsSame_V<CVT, bool> or IsSame_V<CVT, char> or IsSame_V<CVT, signed char> or
     IsSame_V<CVT, unsigned char> or IsSame_V<CVT, short> or IsSame_V<CVT, unsigned short> or
     IsSame_V<CVT, int> or IsSame_V<CVT, unsigned> or IsSame_V<CVT, long> or
     IsSame_V<CVT, unsigned long> or IsSame_V<CVT, long long> or
     IsSame_V<CVT, unsigned long long>>
    {
    };

    template<typename T>
    constexpr bool IsIntegral_V = IsIntegral<T>::Value;


    template<typename T>
    struct IsFunction : BoolConstant<__is_function(T)>
    {
    };

    template<typename T>
    constexpr bool IsFunction_V = IsFunction<T>::Value;


    template<typename T, typename... Ts>
    struct IsAnyTypeOf : BoolConstant<IsSame_V<T, Ts>...>
    {
    };

    template<typename T, typename... Ts>
    constexpr bool IsAnyTypeOf_V = IsAnyTypeOf<T, Ts...>::Value;


    template<typename T>
    struct IsFloatingPoint : BoolConstant<IsAnyTypeOf_V<T, float, double, long double>>
    {
    };

    template<typename T>
    struct IsArithmetic : Or<IsIntegral<T>, IsFloatingPoint<T>>
    {
    };

    template<typename T>
    constexpr bool IsArithmetic_V = IsArithmetic<T>::Value;

    template<typename T, bool = IsArithmetic_V<T>>
    struct IsSignedHelper : FalseType
    {
    };

    template<typename T>
    struct IsSignedHelper<T, true> : BoolConstant<T(-1) < T(0)>
    {
    };

    template<typename T>
    struct IsSigned : BoolConstant<IsSignedHelper<T>::Value>
    {
    };

    template<typename T>
    using IsSigned_T = IsSigned<T>::Type;
    template<typename T>
    constexpr bool IsSigned_V = IsSigned<T>::Value;

    template<typename T>
    struct IsUnsigned : BoolConstant<And<IsArithmetic<T>, Not<IsSigned_T<T>>>::Type>
    {
    };

    template<typename T>
    using IsUnsigned_T = IsUnsigned<T>::Type;

    template<typename T>
    constexpr bool IsUnsigned_V = IsUnsigned<T>::Value;


    template<typename T>
    struct IsEnum : BoolConstant<__is_enum(T)>
    {
    };

    template<typename T>
    constexpr bool IsEnum_V = IsEnum<T>::Value;

    template<typename T>
    struct IsArray : BoolConstant<__is_array(T)>
    {
    };

    template<typename T>
    constexpr bool IsArray_V = IsArray<T>::Value;


    template <typename T>
    struct IsClass : BoolConstant<__is_class(T)>
    {};

    template<typename T>
    constexpr bool IsClass_V = IsClass<T>::Value;


} // namespace ESTD
