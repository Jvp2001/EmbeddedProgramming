//
// Created by mirror on 21/12/2026.
//

export module ESTD:Result;
import :BaseTypes;
import :Concepts;
import :Expected;
import :Error;
import :Compiler;

namespace ESTD
{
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

        // Value constructors (disabled when T = void).
        template<typename U = T>
            requires(not SameAs<T, void> and SameAs<RemoveCVRef_T<U>, Result>)
        constexpr Result(U&& Value) noexcept : Inner{Forward<U>(Value)}
        {
        }

        // Error constructors
        template<typename E>
        constexpr Result(const Unexpected<E>& U) noexcept : Inner{U}
        {
        }

        template<typename E>
        constexpr Result(Unexpected<E>&& U) noexcept : Inner{Forward<E>(U)}
        {
        }

        // Observers
        constexpr bool HasValue() const noexcept { return Inner.HasValue(); }
        constexpr explicit operator bool() const noexcept { return HasValue(); }

        template<typename TSelf>
        constexpr auto&& Value(this TSelf&& Self) noexcept
        {
            return ForwardLike<TSelf>(Self.Inner.Value());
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
        constexpr decltype(auto) AndThen(this TSelf&& Self, Fn&& Function) noexcept
        {
            return ForwardLike<TSelf>(Self.Inner.AndThen(Forward<Fn>(Function)));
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
        Expected<T, ErrorType> Inner;
    };
} // namespace ESTD
