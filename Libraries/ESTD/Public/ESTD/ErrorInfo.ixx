//
// Created by mirror on 21/12/2026.
//

export module ESTD:Error;
import :BaseTypes;
import :Concepts;
import :Array;
import :Functional;
import :Expected;
import :Compiler;

export namespace ESTD
{
    enum struct ErrorDomain : uint8
    {
        None = 0,
        Hardware, // UART, CAN, Clock, Flash
        Board, // BSP pin, rail or external IC Init.
        Service, // Protocol framing, storage, crypto, timers.
        Application // State machine, business logic.
    };

    // Compact 32-bit Error Identifier (Domain + Subsystem + Specific Error Code)
    struct ErrorID
    {
        ErrorDomain Domain{};
        uint8 Subsystem{}; // Examples 1=UART, 2=I2C
        uint16 Code{}; // Layer-specific enum value cast to a uint16.
        const char* Message{""}; // Points to a .rodata literal (4 bytes on a 32-bit MC)

        constexpr auto IsOkay() const noexcept
        {
            return Domain == ErrorDomain::None;
        }

        friend constexpr bool operator==(const ErrorID&, const ErrorID&) noexcept = default;
    };

    template<typename TEnum>
    struct ErrorEnumTraits
    {
        static constexpr bool IsErrorEnum{};
    };


    // Type-erased view of any Error<MaxDepth>, so the hook does not depend on MaxDepth.
    struct ErrorView
    {
        ErrorID ID{};
        uint8 Depth{};
        const uintptr_t* Frames{};
    };


    template<typename TEnum>
    concept ErrorEnum = Enum<TEnum> and ErrorEnumTraits<TEnum>::IsErrorEnum;

    template<ErrorEnum TEnum>
    constexpr auto MakeErrorID(TEnum Code, const char* Message = nullptr) noexcept -> ErrorID
    {
        return {.Domain = ErrorEnumTraits<TEnum>::Domain,
                .Subsystem = ErrorEnumTraits<TEnum>::Subsystem,
                .Code = static_cast<decltype(ErrorID::Code)>(Code),
                .Message = Message};
    }

    // Fixed-sized Callstack
    template<size_t MaxDepth = 16>
    struct CallStack
    {
        Array<uintptr_t, MaxDepth> Frames;
        uint8 Depth{};

        constexpr auto Push(uintptr_t Frame) noexcept -> void
        {
            if (Depth < MaxDepth)
            {
                Frames[Depth++] = Frame;
            }
        }

        constexpr const auto begin() const noexcept -> uintptr_t*
        {
            return Frames;
        }
        constexpr const auto end() const noexcept -> uintptr_t*
        {
            return Frames;
        }
        constexpr const auto cbegin() const noexcept -> uintptr_t*
        {
            return Frames;
        }
        constexpr const auto cend() const noexcept -> uintptr_t*
        {
            return Frames;
        }
        constexpr const auto size() const noexcept -> size_t
        {
            return Depth;
        }
        constexpr const auto Size() const noexcept -> size_t
        {
            return Depth;
        }
        constexpr auto empty() const noexcept -> bool
        {
            return Depth == 0;
        }
        constexpr auto Empty() const noexcept -> bool
        {
            return Depth == 0;
        }

        friend constexpr auto operator==(const CallStack& A, const CallStack& B) noexcept -> bool = default;
    };


    template<size_t MaxDepth = 16>
    struct ErrorInfo
    {
        ErrorID ID{};
        CallStack<MaxDepth> Stack;

        constexpr ErrorInfo() noexcept = default;

        constexpr explicit ErrorInfo(ErrorID ID, uintptr_t OriginPC = 0) noexcept : ID{ID}
        {
            if (OriginPC not_eq 0)
            {
                Stack.Push(OriginPC);
            }
        }

        constexpr auto AddFrame(uintptr_t Frame) noexcept -> void
        {
            Stack.Push(Frame);
        }


        constexpr explicit operator ErrorView() noexcept
        {
            return {.ID = ID, .Depth = Stack.Depth, .Frames = Stack.Frames};
        }

        friend constexpr auto operator==(const ErrorInfo& A, const ErrorInfo& B) noexcept -> bool = default;
    };

    using ErrorHookFn = FunctionRef<void(const ErrorView&) noexcept>;
} // namespace ESTD

namespace ESTD::Detail
{
    inline ErrorHookFn GlobalErrorHook{};
}

namespace ESTD
{
    inline auto SetErrorHook(ErrorHookFn Hook) noexcept -> void
    {
        Detail::GlobalErrorHook = Hook;
    }

    inline auto ClearErrorHook() noexcept -> void
    {
        Detail::GlobalErrorHook = {};
    }


    template<ErrorEnum TEnum, size_t MaxDepth = 16>
    [[gnu::always_inline]] constexpr auto Fail(TEnum Code, const char* Message = nullptr,
                                               void* ReturnAddress = Compiler::GetReturnAddress(0)) noexcept
            -> Unexpected<ErrorInfo<MaxDepth>>
    {
        auto Err = ErrorInfo<MaxDepth>{MakeErrorID(Code, Message), reinterpret_cast<uintptr_t>(ReturnAddress)};
        if (Detail::GlobalErrorHook)
        {
            Detail::GlobalErrorHook(Err);
        }

        return Unexpected{Forward<ErrorInfo<MaxDepth>>(Err)};
    }
} // namespace ESTD
