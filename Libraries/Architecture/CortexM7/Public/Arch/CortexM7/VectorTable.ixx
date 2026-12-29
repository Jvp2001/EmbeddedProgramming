//
// Created by mirror on 28/12/2026.
//
module;
#include <ESTD/Macros.h>
export module Arch.CortexM7:VectorTable;
import ESTD;
import :NVIC;

extern "C" NORETURN void Default_Handler() noexcept;

export namespace Arch::CortexM7
{
    using ISRFunction = void (*)();
    template<IRQEnum IRQ>
    consteval auto MaxIRQNumber() -> ESTD::size_t
    {
        ESTD::size_t MaxValue{};
        template for (constexpr auto E: ESTD::Meta::EnumeratorsOf<IRQ>())
        {
            const auto Val = static_cast<ESTD::size_t>([:E:]);
            if (Val > MaxValue)
            {
                MaxValue = Val;
            }
        }

        return MaxValue;
    }




    template<auto Line>
    void OnIRQ() noexcept
    {
        Default_Handler();
    }


    template<IRQEnum IRQ, ESTD::size_t NumberOfCoreInterrupts = 16>
    struct VectorTable
    {
        static constexpr ESTD::size_t CoreSlots{NumberOfCoreInterrupts};
        static constexpr ESTD::size_t IrqCount{MaxIRQNumber<IRQ>() + 1};
        // Slot 0 is the stack pointer, held separately
        static constexpr ESTD::size_t HandlerSlots{CoreSlots + IrqCount - 1};

        const void* InitialStackPointer{};
        ESTD::Array<ISRFunction, HandlerSlots> Handlers{};

        consteval VectorTable(const void* StackTop, ISRFunction Reset) noexcept
            : InitialStackPointer{StackTop}
        {
            Handlers.Fill(&Default_Handler);

            template for (constexpr auto E: ESTD::Meta::EnumeratorsOf<CoreException>())
            {
                constexpr auto Line = [:E:];
                Handlers[static_cast<ESTD::size_t>(16 + static_cast<int>(Line)) - 1] = &OnIRQ<Line>;
            }

            template for (constexpr auto E: ESTD::Meta::EnumeratorsOf<IRQ>())
            {
                constexpr auto Line = [:E:];
                Handlers[static_cast<ESTD::size_t>(Line) + CoreSlots - 1] = &OnIRQ<Line>;
            }

            // Last, so nothing above can overwrite it
            Handlers[0] = Reset;
        }
    };
} // namespace Arch::CortexM7
