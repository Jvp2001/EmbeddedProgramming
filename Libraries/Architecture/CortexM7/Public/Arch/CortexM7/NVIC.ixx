//
// Created by mirror on 28/12/2026.
//

export module Arch.CortexM7:NVIC;
import :SystemControlBlock;
import ESTD;
import Hardware;
namespace Arch::CortexM7
{
    namespace Registers::NVIC
    {
        struct RegisterLayout
        {
            ESTD::uint32 Bits : 32;
        };


    } // namespace Registers::NVIC


    export template <typename E>
    concept IRQEnum = ESTD::Enum<E> and ESTD::UnsignedIntegral<ESTD::UnderlyingType_T<E>>;


    export struct NVIC
    {
        static constexpr ESTD::uintptr_t Base{0xE000'E100};
        static constexpr ESTD::uintptr_t ISERBase{Base + 0x000}; // Set-Enable
        static constexpr ESTD::uintptr_t ICERBase{Base + 0x080}; // Clear-Enable
        static constexpr ESTD::uintptr_t ICPRBase{Base + 0x180}; // Clear-Pending
        static constexpr ESTD::uintptr_t IPRBase{Base + 0x300}; // Byt-accessible Priority


        template <IRQEnum EIRQ>
        static auto EnableIRQ(EIRQ IRQ) noexcept -> void
        {
            const ESTD::uintptr_t Num = static_cast<ESTD::uint16>(IRQ);
            const ESTD::uintptr_t Address = ISERBase + Num / 32u * 4;
            Hardware::OffsetRegister<Registers::NVIC::RegisterLayout, Hardware::WriteOnly, 0>::Write(Address, Registers::NVIC::RegisterLayout{.Bits =  1u << (Num % 32u)});
        }

        template <IRQEnum EIRQ>
        static auto DisableIRQ(EIRQ IRQ) noexcept -> void
        {
            const ESTD::uintptr_t Num = static_cast<ESTD::uint16>(IRQ);
            const ESTD::uintptr_t Address = ICERBase + Num / 32u * 4;
            Hardware::OffsetRegister<Registers::NVIC::RegisterLayout, Hardware::WriteOnly, 0>::Write(Address, {1u << (Num % 32u)});
            asm volatile("dsb 0xF\n\tsib" ::: "memory");

        }

        template <IRQEnum EIRQ>
        static auto SetPriority(EIRQ IRQ, ESTD::uint8 Priority4Bit) noexcept -> void
        {
            // Cortex-M7 implements top 4 bits of each 8-bit IPR byte
            Hardware::OffsetRegister<Registers::SCB::PriorityLayout, Hardware::WriteOnly, 0>::Write(IPRBase + static_cast<ESTD::uint16>(IRQ), Registers::SCB::PriorityLayout{.Priority = Priority4Bit});


        }


        static auto SetPriority(CoreException Exception, ESTD::uint8 Priority4Bit) noexcept -> void
        {
            // Cortex-M7 implements top 4 bits of each 8-bit IPR byte
            SCB::SetExceptionPriority(Exception, Priority4Bit);


        }





    };
} // namespace Arch::CortexM7
