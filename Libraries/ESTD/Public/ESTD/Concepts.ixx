//
// Created by mirror on 16/12/2026.
//

export module ESTD:Concepts;
import :BaseTypes;
import :TypeTraits;


export namespace ESTD
{
    template<typename T, typename U>
    concept SameAs = IsSame_V<T, U>;

    template<typename T>
    concept TriviallyCopyable = IsTriviallyCopyable_V<T>;

    template<typename T>
    concept TriviallyConstructibleFrom = TriviallyCopyable<T> and IsTriviallyConstructible_V<T>;

    template<typename T>
    concept TriviallyDestructible = IsTriviallyDestructible_V<T>;
    template<typename From, typename To>
    concept ConvertibleTo = IsConvertibleTo_V<From, To> and requires { static_cast<From>(declval<From>()); };

    template<typename T>
    concept Destructible = IsDestructible_V<T>;

    template<typename T, typename... Args>
    concept ConstructibleFrom = IsConstructible_V<T, Args...> and Destructible<T>;

    template<typename T>
    concept DefaultConstructible = IsDefaultConstructible_V<T>;

    template<typename T>
    concept DefaultInitializable = ConstructibleFrom<T>

                                   and requires
                                       {
                                           T{};
                                           ::new (static_cast<void*>(nullptr)) T; // Default-initialisation works
                                       };
    template<typename T>
    concept DefaultInitialisable = DefaultInitializable<T>;


    template<typename T>
    concept MoveConstructible = IsMoveConstructible_V<T> and ConvertibleTo<T, T> and ConstructibleFrom<T, T>;

    template<typename T>
    concept CopyConstructible =
            IsCopyConstructible_V<T> and MoveConstructible<T> and ConstructibleFrom<T, T&> and ConvertibleTo<T&, T> and
            ConstructibleFrom<T, const T&> and ConvertibleTo<const T&, T> and ConstructibleFrom<T, const T> and
            ConvertibleTo<const T, T>;

    template<typename LHS, typename RHS>
    concept AssignableFrom = IsLValueReference_V<LHS> and

                             requires(LHS Lhs, RHS Rhs) { Lhs = static_cast<RHS&&>(Rhs); };

    template<typename T>
    concept Movable = IsObject_V<T> and MoveConstructible<T> and AssignableFrom<T&, T>;

    template<typename T>
    concept Copyable = CopyConstructible<T> and Movable<T> and AssignableFrom<T&, T&> and
                       AssignableFrom<T, const T&> and AssignableFrom<T&, const T>;

    // Helper concept for symmetric == and != between Iterator and Sentinel
    template<typename Type, typename UType>
    concept WeaklyEqualityComparableWith = requires(const RemoveReference_T<Type>& T, const RemoveCV_T<UType>& U)
    {
        {
            T == U
        } -> SameAs<bool>;
        {
            T not_eq U
        } -> SameAs<bool>;
        // Preventing one-way comparisons
        {
            U == T
        } -> SameAs<bool>;
        {
            U not_eq T
        } -> SameAs<bool>;
    };

    // Semiregular = Copyable + DefaultInitialisable
    template<typename T>
    concept Seimiregular = Copyable<T> and DefaultInitialisable<T>;

    // EqualityComparable = Semiregular + EqualityComparable (supports == and !=)
    template<typename T>
    concept EqualityComparable = WeaklyEqualityComparableWith<T, T>;

    template<typename T>
    concept Regular = Seimiregular<T> and EqualityComparable<T>;


    template<typename Child, typename Base>
    concept DerivedFrom = IsBaseOf_V<Base, Child>;

    template<typename Base, typename Child>
    concept BaseOf = DerivedFrom<Child, Base>;

    template<typename T, typename... Ts>
    concept OneOf = (SameAs<T, Ts> || ...);


    template<typename T>
    concept Integral = IsIntegral_V<T>;

    template<typename T>
    concept Unsigned = IsUnsigned_V<T>;

    template<typename T>
    concept UnsignedIntegral = Integral<T> and Unsigned<T>;

    template<typename T>
    concept Signed = IsSigned_V<T>;

    template<typename T>
    concept SignedIntegral = Signed<T> and Integral<T>;


    template<typename Type>
    concept Dereferenceable = requires(Type T)
    {
        {
            *T
        };
    };


    template<typename T>
    concept LValueReference = IsLValueReference_V<T>;

    template<typename T>
    concept RValueReference = IsRValueReference_V<T>;


    template<typename Sentinel, typename Iterator>
    concept SentinelFor = requires(const Iterator& It, const Sentinel& S)
    {
        {
            It == S
        } -> SameAs<bool>;
        {
            It not_eq S
        } -> SameAs<bool>;
    };

    template<typename T>
    concept Pointer = IsPointer_V<T>;

    template<typename Fn, typename... Args>
    concept Invocable = IsInvocable_V<Fn, Args...>;

    template<typename Fn, typename... Args>
    concept NoThrowInvocable = IsNoThrowInvocable_V<Fn, Args...>;

    template<typename T, typename... Types>
    concept AnyOf = (SameAs<T, Types> or ...);

    template<typename T, typename... Types>
    concept AllTheSame = (SameAs < T, Types> and ...);


    template<typename T, typename... Ts>
    concept SameSize = ((sizeof(T) == sizeof(Ts)) && ...);

    template<typename T>
    concept ArrayType = IsArray_V<T>;

    template<typename T>
    concept Enum = IsEnum_V<T>;


    template<typename T>
    concept Class = IsClass_V<T>;

    template <typename E, typename Other>
    concept SameUnderlyingEnum = Enum<E> and Enum<Other> and SameAs<UnderlyingType_T<E>, UnderlyingType_T<Other>>;
} // namespace ESTD
