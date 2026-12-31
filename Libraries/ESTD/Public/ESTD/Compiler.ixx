//
// Created by mirror on 21/12/2026.
//

export module ESTD:Compiler;
import :BaseTypes;
import :String;
export namespace ESTD::Compiler
{
    /**
     *
     * @param Level The function in the call stack to get the return address for.
     * 0 = Current.
     * 1 = Caller
     * 2 = Caller's Parent
     * 3 = Etc.
     * @return The return address of that function
     */
    template<uint32_t Level = 0>
    [[nodiscard, __gnu__::always_inline]] constexpr auto GetReturnAddress() noexcept -> void*
    {
        return __builtin_return_address(Level);
    }


    // Deliberately non constexpr
    template<FixedString Msg>
    [[__gnu__::always_inline]] auto HaltCompilation() noexcept -> void
    {

        __builtin_trap();
    }
} // namespace ESTD::Compiler
