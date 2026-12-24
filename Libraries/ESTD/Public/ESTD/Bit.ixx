//
// Created by mirror on 20/12/2026.
//

export module ESTD:Bit;
import :Concepts;
export namespace ESTD
{
    template<typename TFrom, typename TTo>
        requires SameSize<TFrom, TTo>
    constexpr auto BitCast(const TFrom& From)
    {
        return __builtin_bit_cast(TTo, From);
    }
} // namespace ESTD
