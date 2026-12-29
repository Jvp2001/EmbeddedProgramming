//
// Created by mirror on 19/12/2026.
//

export module ESTD:Move;
import :Concepts;

namespace ESTD
{
    template<typename TP, typename UP> // TP must be a reference and UP an lvalue reference
    struct LikeImpl;

    template<typename TP, typename UP>
    struct LikeImpl<TP&, UP&> : WithType<UP&>
    {
    };

    template<typename TP, typename UP>
    struct LikeImpl<const TP&, UP&> : WithType<const UP&>
    {
    };

    template<typename TP, typename UP>
    struct LikeImpl<TP&&, UP&> : WithType<UP&&>
    {
    };

    template<typename TP, typename UP>
    struct LikeImpl<const TP&&, UP&> : WithType<const UP&&>
    {
    };

    template<typename TP, typename UP>
    using Like_T = LikeImpl<TP&&, UP&>::Type;
} // namespace ESTD

namespace ESTD
{
    export template<typename TP>
    [[__nodiscard__, __gnu__::__always_inline__]] constexpr auto Move(TP&& T) noexcept -> RemoveReference_T<TP>
    {
        return static_cast<RemoveReference_T<TP>&&>(T);
    }

    export template<typename Tp>
    struct MoveIfNoExceptCond : And<IsNoThrowMoveConstructible<Tp>, IsCopyConstructible_T<Tp>>
    {
    };

    export template<typename Tp>
    inline constexpr bool MoveIfNoExceptCond_V = MoveIfNoExceptCond<Tp>::Value;

    export template<class TP>
    [[nodiscard, __gnu__::__always_inline__]] constexpr auto MoveIf(TP&& T) noexcept
            -> Conditional_T<MoveIfNoExceptCond_V<TP>, const TP&, TP&&>
    {
        return Move(T);
    }

    export template<typename TP>
    [[nodiscard, __gnu__::__always_inline__]] constexpr auto addressof(TP& T) noexcept -> TP*
    {
        return __builtin_addressof(T);
    }

    export template<typename TP>
    const auto addressof(const TP&&) = delete ("addressof cannot work on temporaries!");

    export template<typename TP>
    [[nodiscard, __gnu__::__always_inline__]] constexpr auto AddressOf(TP& T) noexcept -> TP*
    {
        return addressof(T);
    }

    export template<typename TP>
    const auto AddressOf(const TP&&) = delete ("AddressOf cannot work on temporaries!");

    export template<typename TP>
    [[nodiscard, __gnu__::__always_inline__]] constexpr auto forward(RemoveReference_T<TP>& T) noexcept -> TP&&
    {
        return static_cast<TP&&>(T);
    }

    export template<typename TP>
        requires(not IsLValueReference_V<TP>)
    constexpr auto Forward(RemoveReference_T<TP>&& T) noexcept -> TP&&
    {
        return static_cast<TP&&>(T);
    }
    export template<typename TP>
    constexpr auto Forward(RemoveReference_T<TP>& T) noexcept -> TP&&
    {
        return static_cast<TP&&>(T);
    }


    template<typename TP, typename UP>
    [[nodiscard, __gnu__::__always_inline__]] constexpr auto ForwardLike(UP&& T) noexcept -> Like_T<TP, UP>
    {
        return static_cast<Like_T<TP, UP>>(T);
    }

    template<typename TP, typename UP>
    [[nodiscard, __gnu__::__always_inline__]] constexpr auto forward_like(UP&& T) noexcept -> Like_T<TP, UP>
    {
        return ForwardLike(T);
    }
} // namespace ESTD
