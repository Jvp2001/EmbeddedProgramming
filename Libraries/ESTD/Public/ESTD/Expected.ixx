//
// Created by mirror on 16/12/2026.
//

export module ESTD:Expected;
import :BaseTypes;
import :Concepts;
import :Move;
import :New;

namespace ESTD
{
    struct InPlace_T
    {
        explicit InPlace_T() = default;
    };

    inline constexpr InPlace_T InPlace {};

    struct Unexpected_T
    {
        explicit Unexpected_T() = default;
    };

    inline constexpr Unexpected_T Unexpect {};

    export template<typename E>
    class Unexpected
    {
    public:
        constexpr explicit Unexpected(const E& Err) : Err(Err)
        {
        }

        constexpr explicit Unexpected(E&& Err) : Err(Move(Err))
        {
        }

        template<typename... Arguments>
        constexpr explicit Unexpected(InPlace_T, const Arguments&&... Args)
            : Err(Forward<Arguments>(Args)...)
        {
        }

        template <typename TSelf>
        constexpr auto&& Error(this TSelf&& Self) noexcept
        {
            return ForwardLike<TSelf>(Self.Err);
        }

        friend constexpr bool operator==(const Unexpected&, const Unexpected&) noexcept = default;

    private:
        E Err;
    };


    // Primary template
    export template<typename T, typename E>
    class Expected
    {
    public:
        using ValueType = T;
        using ErrorType = E;

        constexpr Expected() noexcept requires (DefaultConstructible<T>)
            : HasVal(true)
        {
            new(&Val) T();
        }

        constexpr Expected(const T& Value) noexcept
            : HasVal(true)
        {
            new(&Val) T(Value);
        }

        constexpr Expected(T&& Value) noexcept
            : HasVal(true)
        {
            new(&Val) T(Move(Value));
        }

        // In-place value constructor
        template<typename... Arguments>
        constexpr explicit Expected(InPlace_T, const Arguments&&... Args)
            : HasVal(true)
        {
            new(&Val) T(Forward<Arguments>(Args)...);
        }

        template<typename G>
        constexpr Expected(const Unexpected<G>& U) noexcept
        {
            new(&Err) E(U.Error());
        }

        template<typename G>
        constexpr Expected(Unexpected<G>&& U) noexcept
        {
            new(&Err) E(Move(U.Error()));
        }

        template<typename... Arguments>
        constexpr explicit Expected(Unexpected_T, Arguments&&... Args)
        {
            new(&Err) E(Forward<Arguments>(Args)...);
        }

        constexpr Expected(const Expected& Other) noexcept
            : HasVal(Other.HasVal)
        {
            if (Other.HasVal)
            {
                new(&Val) T(Other.Val);
            }
            else
            {
                new(&Err) E(Other.Err);
            }
        }

        constexpr Expected(Expected&& Other) noexcept
            : HasVal(Other.HasVal)
        {
            if (Other.HasVal)
            {
                new(&Val) T(Move(Other.Val));
            }
            else
            {
                new(&Err) E(Move(Other.Err));
            }
        }

        constexpr Expected& operator=(Expected&& Other) noexcept
        {
            if (this == &Other)
            {
                return *this;
            }
            if (HasVal and Other.HasVal)
            {
                Val = Move(Other.Val);
            }
            else if (not HasVal and not Other.HasVal)
            {
                Err = Move(Other.Err);
            }
            else
            {
                Destroy();
                HasVal = Other.HasVal;
                if (HasVal)
                {
                    new(&Val) T(Move(Other.Val));
                }
                else
                {
                    new(&Err) E(Other.Err);
                }
            }

            return *this;
        }

        constexpr Expected& operator=(const Expected& Other) noexcept
        {
            if (this == &Other)
            {
                return *this;
            }
            if (HasVal and Other.HasVal)
            {
                Val = Other.Val;
            }
            else if (not HasVal and not Other.HasVal)
            {
                Err = Other.Err;
            }
            else
            {
                Destroy();
                HasVal = Other.HasVal;
                if (HasVal)
                {
                    new(&Val) T(Other.Val);
                }
                else
                {
                    new(&Err) E(Other.Err);
                }
            }

            return *this;
        }



        constexpr ~Expected() noexcept
            requires(TriviallyDestructible<T> and TriviallyDestructible<E>) = default;

        constexpr ~Expected() noexcept
        {
            Destroy();
        }

        // Observers
        constexpr bool HasValue() const noexcept
        {
            return HasVal;
        }

        constexpr explicit operator bool() const noexcept
        {
            return HasVal;
        }

        template <typename TSelf>
        constexpr auto&& Value(this TSelf&& Self) noexcept
        {
            return static_cast<TSelf&&>(Self).Val;
        }

        template <typename TSelf>
        constexpr auto&& Error(this TSelf&& Self) noexcept
        {
            return static_cast<TSelf&&>(Self).Err;
        }

        template <typename U>
        constexpr T ValueOr(U&& DefaultVal) const& noexcept
        {
            return HasVal ? Val : static_cast<T>(Move(DefaultVal));
        }
        template <typename U>
        constexpr T ValueOr(U&& DefaultVal) && noexcept
        {
            return HasVal ? Move(Val) : static_cast<T>(Move(DefaultVal));
        }

        // Monadic pipeline operations
        template <typename TSelf, typename Fn>
        constexpr auto AndThen(this TSelf&& Self, Fn&& Function)noexcept
        {
            using Ret = decltype(Function(static_cast<TSelf&&>(Self).Val));
            if (Self.HasVal)
            {
                return Function(static_cast<TSelf&&>(Self).Val);
            }
            return Ret(Unexpect, static_cast<TSelf&&>(Self).Err);
        }

        template <typename TSelf, typename Fn>
        constexpr auto Transform(this TSelf&& Self, Fn&& Function) noexcept
        {
            using U = RemoveCVRef_T<decltype(Function(static_cast<TSelf&&>(Self).Val))>;
            if (Self.HasVal)
            {
                return Expected<U, E>(InPlace, Function(static_cast<TSelf&&>(Self).Val));
            }

            return Expected<U, E>(Unexpect, Function(static_cast<TSelf&&>(Self).Err));
        }
        template <typename TSelf, typename Fn>
        constexpr auto OrElse(this TSelf&& Self, Fn&& Function) noexcept
        {
            using Ret = decltype(Function(static_cast<TSelf&&>(Self).Err));

            if (not Self.HasVal)
            {
                return Function(static_cast<TSelf&&>(Self).Err);
            }
            return Ret(InPlace, Function(static_cast<TSelf&&>(Self).Val));
        }

        friend constexpr auto operator==(const Expected& Lhs, const Expected& Rhs) noexcept
        {
            if (Lhs.HasVal not_eq Rhs.HasVal)
            {
                return false;
            }

            return Lhs.HasVal ? Lhs.Val == Rhs.Val : Lhs.Err == Rhs.Err;
        }
    private:
        union
        {
            T Val;
            E Err;
        };

        bool HasVal {};

        constexpr auto Destroy() noexcept -> void
        {
            if constexpr (not TriviallyDestructible<T> or not TriviallyDestructible<E>)
            {
                if (HasVal)
                {
                    Val.~T();
                }
                else
                {
                    Err.~E();
                }
            }
        }
    };
}
namespace ESTD
{
    template <typename E>
    class Expected<void, E>
    {

    public:
        using ValueType = void;
        using ErrorType = E;

        constexpr Expected() noexcept
            : Dummy{}, HasVal(true)
        {

        }

        template<typename G>
      constexpr Expected(const Unexpected<G>& U) noexcept
        {
            new(&Err) E(U.Error());
        }

        template<typename G>
        constexpr Expected(Unexpected<G>&& U) noexcept
        {
            new(&Err) E(Move(U.Error()));
        }

        template<typename... Arguments>
        constexpr explicit Expected(Unexpected_T, Arguments&&... Args)
        {
            new(&Err) E(Forward<Arguments>(Args)...);
        }

        constexpr Expected& operator=(Expected&& Other) noexcept
        {
            if (this == &Other)
            {
                return *this;
            }
            if (not HasVal and not Other.HasVal)
            {
                Err = Move(Other.Err);
            }
            else if (HasVal and not Other.HasVal)
            {
                HasVal = false;
                new (&Err) E(Move(Other.Err));
            }
            else if (not HasVal and Other.HasVal)
            {
                if constexpr (not TriviallyDestructible<E>)
                {
                    Other.Err.~E();
                }
                HasVal = true;
                Dummy = {};
            }
            return *this;
        }
        constexpr Expected& operator=(const Expected& Other) noexcept
        {
            if (this == &Other)
            {
                return *this;
            }
            if (not HasVal and not Other.HasVal)
            {
                Err = Other.Err;
            }
            else if (HasVal and not Other.HasVal)
            {
                HasVal = false;
                new (&Err) E(Other.Err);
            }
            else if (not HasVal and Other.HasVal)
            {
                if constexpr (not TriviallyDestructible<E>)
                {
                    Other.Err.~E();
                }
                HasVal = true;
                Dummy = {};
            }
            return *this;
        }

        constexpr ~Expected() noexcept
            requires(TriviallyDestructible<E>) = default;

        constexpr ~Expected() noexcept
        {
            if (not HasVal)
            {
                Err.~E();
            }
        }

         // Observers
        constexpr bool HasValue() const noexcept
        {
            return HasVal;
        }

        constexpr explicit operator bool() const noexcept
        {
            return HasVal;
        }

        template <typename TSelf>
        constexpr auto&& Error(this TSelf&& Self) noexcept
        {
            return ESTD::ForwardLike<TSelf>(Self.Err);
        }


        // Monadic pipeline operations
        template <typename TSelf, typename Fn>
        constexpr auto AndThen(this TSelf&& Self, Fn&& Function)noexcept
        {
            using Ret = decltype(Function(static_cast<TSelf&&>(Self).Val));
            if (Self.HasVal)
            {
                return Function(static_cast<TSelf&&>(Self).Val);
            }
            return Ret(Unexpect, static_cast<TSelf&&>(Self).Err);
        }

        template <typename TSelf, typename Fn>
        constexpr auto OrElse(this TSelf&& Self, Fn&& Function) noexcept
        {
            using Ret = decltype(Function(static_cast<TSelf&&>(Self).Err));

            if (not Self.HasVal)
            {
                return Function(static_cast<TSelf&&>(Self).Err);
            }
            return Ret{};
        }

        friend constexpr auto operator==(const Expected& Lhs, const Expected& Rhs) noexcept
        {
            if (Lhs.HasVal not_eq Rhs.HasVal)
            {
                return false;
            }

            return Lhs.HasVal ? true : Lhs.Err == Rhs.Err;
        }



    private:
        union
        {
            char Dummy;
            E Err;
        };

        bool HasVal {};

    };
}
