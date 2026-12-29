export module ESTD:Bit;
import :Concepts;

export namespace ESTD
{
    template<typename TTo, typename TFrom>   // TTo first, TFrom deduced
        requires SameSize<TFrom, TTo>
    [[nodiscard]] constexpr auto BitCast(const TFrom& From) noexcept -> TTo
    {
        return __builtin_bit_cast(TTo, From);
    }
} // namespace ESTD