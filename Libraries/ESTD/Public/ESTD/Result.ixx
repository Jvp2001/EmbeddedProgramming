//
// Created by mirror on 21/12/2026.
//

module;
#include "Macros.h"
export module ESTD:Result;
import :BaseTypes;
import :Concepts;
import :Expected;
import :Error;
import :Compiler;
import :Move;

namespace ESTD
{
    // What Error() carries until a Result turns it into ErrorInfo<MaxDepth>.
    export struct ErrorSite
    {
        ErrorID ID;
        void* Address;
    };

    export template<typename T, size_t MaxDepth = 16>
    class Result
    {
    public:
        using ValueType = T;
        using ErrorType = ErrorInfo<MaxDepth>;

        constexpr Result() noexcept
            requires(SameAs<T, void> or ConstructibleFrom<T>)
            : Inner{}
        {
        }

        // Value constructor (disabled when T = void).
        template<typename U = T>
            requires(not SameAs<T, void> and not SameAs<RemoveCVRef_T<U>, Result> and ConstructibleFrom<T, U>)
        constexpr Result(U&& Value) noexcept : Inner{T(Forward<U>(Value))}
        {
        }

        // Error constructors
        constexpr Result(Unexpected<ErrorSite> Failure) noexcept : Inner{MakeError(Failure.Error())}
        {
        }

        template<typename E>
        constexpr Result(const Unexpected<E>& U) noexcept : Inner{U}
        {
        }

        template<typename E>
        constexpr Result(Unexpected<E>&& U) noexcept : Inner{Move(U)}
        {
        }

        // Observers
        constexpr bool HasValue() const noexcept
        {
            return Inner.HasValue();
        }
        constexpr explicit operator bool() const noexcept
        {
            return HasValue();
        }

        template<typename TSelf>
            requires(not SameAs<T, void>)
        constexpr auto&& Value(this TSelf&& Self) noexcept
        {
            return ForwardLike<TSelf>(Self.Inner.Value());
        }

        constexpr auto Value() const noexcept -> void
            requires(SameAs<T, void>)
        {
        }

        template<typename TSelf>
        constexpr auto&& Error(this TSelf&& Self) noexcept
        {
            return ForwardLike<TSelf>(Self.Inner.Error());
        }

        /** Appends caller PC if this Result holds and error, then returns *this
         *
         */
        template<typename TSelf>
        [[gnu::always_inline]] constexpr decltype(auto) Trace(this TSelf&& Self,
                                                              void* ReturnAddr = Compiler::GetReturnAddress(0)) noexcept
        {
            if (not Self.Inner.HasValue())
            {
                Self.Inner.Error().AddFrame(reinterpret_cast<uintptr_t>(ReturnAddr));
            }
            return Forward<TSelf>(Self);
        }

        template<typename TSelf>
        constexpr decltype(auto) LogIfError(this TSelf&& Self)
        {
            if (not Self.Inner.HasValue() and Detail::GlobalErrorHook)
            {
                Detail::GlobalErrorHook(Self.Inner.Error());
            }
            return Forward<TSelf>(Self);
        }

        // Forward monadic operations (wrapping returned Expected back into Result if needed)
        template<typename TSelf, typename Fn>
        constexpr auto AndThen(this TSelf&& Self, Fn&& Function) noexcept
        {
            using Next = RemoveCVRef_T<decltype(Function(ForwardLike<TSelf>(Self.Inner.Value())))>;

            if (Self.Inner.HasValue())
            {
                return Function(ForwardLike<TSelf>(Self.Inner.Value()));
            }

            return Next{Unexpected{ForwardLike<TSelf>(Self.Inner.Error())}};
        }

        template<typename TSelf, typename Fn>
        constexpr auto Transform(this TSelf&& Self, Fn&& Function) noexcept
        {
            using U = RemoveCVRef_T<decltype(Function(ForwardLike<TSelf>(Self.Inner.Value())))>;

            if (Self.Inner.HasValue())
            {
                return Result<U, MaxDepth>(Function(ForwardLike<TSelf>(Self.Inner.Value())));
            }

            return Result<U, MaxDepth>{Unexpected{ForwardLike<TSelf>(Self.Inner.Error())}};
        }

    private:
        static constexpr auto MakeError(const ErrorSite& Site) noexcept -> Unexpected<ErrorType>
        {
            ErrorType Info(Site.ID);
            if !consteval
            {
                Info.AddFrame(reinterpret_cast<uintptr_t>(Site.Address));
            }
            return Unexpected<ErrorType>{Move(Info)};
        }

        Expected<T, ErrorType> Inner;
    };

    export [[nodiscard]] FORCEINLINE constexpr auto Error(ErrorID ID) noexcept -> Unexpected<ErrorSite>
    {
        void* Address = nullptr;
        if !consteval
        {
            Address = Compiler::GetReturnAddress();
        }
        return Unexpected{ErrorSite{.ID = ID, .Address = Address}};
    }

} // namespace ESTD
