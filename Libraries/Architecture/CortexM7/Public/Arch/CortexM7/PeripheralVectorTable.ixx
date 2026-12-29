//
// Created by mirror on 28/12/2026.
//

export module Arch.CortexM7:PeripheralVectorTable;
import :NVIC;
import :VectorTable;
import ESTD;
namespace Arch::CortexM7
{
    export template <IRQEnum IRQ>
    struct PeripheralVectorTable
    {
        static constexpr ESTD::size_t IRQCount = MaxIRQNumber<IRQ>() + 1;
        ESTD::Array<ISRFunction, IRQCount> Entries;

        consteval PeripheralVectorTable(ISRFunction DefaultHandler) noexcept
        {
            for (ESTD::size_t I{0}; I < IRQCount; ++I)
            {
                Entries[I] = DefaultHandler;
            }
        }


        // Type-safe compile-time IRQ binding (e.g., Table.Bind<Irq::Usart1, &OnUsart1>();)
        template <IRQ Line, ISRFunction Handler>
        consteval auto Bind() noexcept -> void
        {
            constexpr ESTD::size_t Index = static_cast<ESTD::size_t>(Line);
            static_assert(Index < IRQCount, "IRQ number exceeds VectorTable bounds!");
            Entries[Index] = Handler;
        }


    };
}

