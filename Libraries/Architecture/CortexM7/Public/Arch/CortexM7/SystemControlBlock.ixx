//
// Created by mirror on 28/12/2026.
//
module;
#include <ESTD/Macros.h>
export module Arch.CortexM7:SystemControlBlock;
import ESTD;
import Hardware;

namespace Arch::CortexM7
{
    enum class CoreException : int8
    {
        Nmi        = -14, // Fixed priority -2 (cannot be changed)
        HardFault  = -13, // Fixed priority -1 (cannot be changed)
        MemManage  = -12, // SHPR1[0] -> index 0
        BusFault   = -11, // SHPR1[1] -> index 1
        UsageFault = -10, // SHPR1[2] -> index 2
        SvCall     = -5,  // SHPR2[3] -> index 7
        DebugMon   = -4,  // SHPR3[0] -> index 8
        PendSv     = -2,  // SHPR3[2] -> index 10
        SysTick    = -1   // SHPR3[3] -> index 11
    };

    namespace Registers::SCB
    {
        // Coprocessor Access Control Register.
        // Enables or disables the FPU (floating-point unit) and ARM Custom Instructions
        struct [[=Hardware::BarrierAfter<Hardware::BarrierKind::InstSync>{}]] CPACRLayout
        {
            [[=Hardware::Reserved{}]] ESTD::uint32 Reserved0: 20;
            ESTD::uint32 CP10 : 2; // FPU single-precision access
            ESTD::uint32 CP11 : 2; // FPU double-precision access
            [[=Hardware::Reserved{}]] ESTD::uint32 Reserved1: 8;

        };
        // Application Interrupt and Reset Control Register
        // Every write must include the VECTKEY magic value 0x05FA in bits [31:16]; otherwise the write is silently ignored.
        // Never set SYSRESETREQ and VECTRESET in the same write — behaviour is unpredictable.
        // SYSRESETREQ resets the core and peripherals but typically retains debug logic, RTC backup domain, and sometimes the watchdog (vendor-dependent).


        namespace VectorKeys
        {
            constexpr auto CommitWrites = 0x05FAu;

        }

        // SCB->AIRCR: Application Interrupt and Reset Control Register (ARMv7-M).
        // Address 0xE000ED0C. Fields are listed from bit 0 upwards, assuming the
        // compiler allocates bit-fields LSB first (as GCC and Clang do on little-endian Arm).
        //
        // Every write must carry 0x05FA in VectorKey, otherwise the hardware ignores it.
        // BarrierAfter requests a DSB, so the write completes before execution continues.
        struct [[=Hardware::BarrierAfter<Hardware::BarrierKind::DataSync>{}]] AIRCRLayout
        {
            // Bit 0. Local core reset. Debug use only: write 0 unless the core is halted.
            [[=Hardware::WriteOnly{}]] ESTD::uint32 VectorReset: 1;

            // Bit 1. Clears all active exception state. Debug use only: write 0 unless halted.
            [[=Hardware::WriteOnly{}]] ESTD::uint32 VectorClearActive: 1;

            // Bit 2. SYSRESETREQ: write 1 to request a system reset.
            // The reset may not be immediate, so spin afterwards.
            [[=Hardware::WriteOneToReset{}]] ESTD::uint32 SystemResetRequest: 1;

            // Bits 7:3. Reserved: do not modify.
            [[=Hardware::Reserved{}]] ESTD::uint32 Reserved0: 5;

            // Bits 10:8. PRIGROUP: splits each interrupt priority into
            // preemption priority and sub-priority.
            [[=Hardware::ReadWrite{}]] ESTD::uint32 PriorityGroup: 3;

            // Bits 14:11. Reserved: do not modify.
            [[=Hardware::Reserved{}]] ESTD::uint32 Reserved1: 4;

            // Bit 15. Data endianness: 0 = little, 1 = big.
            [[=Hardware::ReadOnly{}]] ESTD::uint32 Endianness: 1;

            // Bits 31:16. VECTKEY: write 0x05FA; reads back as 0xFA05.
            ESTD::uint32 VectorKey: 16;
        };

        export struct PriorityLayout
        {
            [[=Hardware::Reserved{}]] ESTD::uint8 Reserved0 : 4; // Bits 3:0, not implemented.
            ESTD::uint8 Priority : 4; // Bits 7:4

        };

        static_assert(sizeof(AIRCRLayout) == 4, "AIRCR must be exactly 32 bits");

        struct [[=HW::BarrierAfter<HW::BarrierKind::InstSync>{}]] SHCSRLayout
        {
            uint32 MemFaultAct    : 1;
            uint32 BusFaultAct    : 1;
            [[=HW::Reserved{}]] uint32 Reserved0 : 1;
            uint32 UsgFaultAct    : 1;
            [[=HW::Reserved{}]] uint32 Reserved1 : 3;
            uint32 SvCallAct      : 1;
            uint32 MonitorAct     : 1;
            [[=HW::Reserved{}]] uint32 Reserved2 : 1;
            uint32 PendSvAct      : 1;
            uint32 SysTickAct     : 1;
            uint32 UsgFaultPended : 1;
            uint32 MemFaultPended : 1;
            uint32 BusFaultPended : 1;
            uint32 SvCallPended   : 1;
            uint32 MemFaultEn     : 1; // Bit 16: Enable dedicated MemManage fault handler
            uint32 BusFaultEn     : 1; // Bit 17: Enable dedicated BusFault handler
            uint32 UsgFaultEn     : 1; // Bit 18: Enable dedicated UsageFault handler
            [[=HW::Reserved{}]] uint32 Reserved3 : 13;
        };

        struct [[=Hardware::BarrierAfter<Hardware::BarrierKind::DataSync>{}]] VTORLayout
        {
            /// Must be aligned to power-of-2 >= total vector table size in bytes (e.g., 1024-byte aligned for 664B table).
            uint32 TableOffset : 32;
        };
    }
    export struct SCB
    {
        static constexpr ESTD::uintptr_t Base = 0xE000'ED00;
        static constexpr ESTD::uintptr_t ShprBase = Base + 0x18; // SHPR1..SHPR3 (12 bytes)

        using VTOR = Hardware::Register<Registers::SCB::VTORLayout, Hardware::ReadWrite, Base + 0x08>;
        using AIRCR = Hardware::Register<Registers::SCB::AIRCRLayout, Hardware::ReadWrite, Base + 0x0C>;
        using SHCSR = Hardware::Register<Registers::SCB::SHCSRLayout, Hardware::ReadWrite, Base + 0x24>;
        using CPACR = Hardware::Register<Registers::SCB::CPACRLayout, Hardware::ReadWrite, Base + 0x88>;


        static constexpr void EnableFPU() noexcept
        {
            CPACR::Modify([](Registers::SCB::CPACRLayout& R)
            {
                R.CP10 = 0b11;
                R.CP11 = 0b11;
            });
            asm volatile("dsb 0xF\n\tisb 0xF" ::: "memory");
            AIRCR::Modify([](Registers::SCB::AIRCRLayout& R)
            {
                R.VectorKey = Registers::SCB::VectorKeys::CommitWrites;
                R.SystemResetRequest = 1;
            });
            for (;;)
            {
                asm volatile("nop");
            }
        }

        // Set priority (0..15) for any configurable CoreException (MemManage..SysTick)
        static constexpr void SetExceptionPriority(CoreException Exception, ESTD::uint8 Priority4Bit) noexcept
        {
            const auto Raw {static_cast<ESTD::int8>(Exception)};
            // Nmi (-14) and HardFault (-13) have fixed hardware priorities.
            if (Raw < -12)
            {
                return;
            }

            const ESTD::uintptr_t Index = static_cast<ESTD::uintptr_t>(Raw + 12);
            HW::OffsetRegister<Registers::SCB::PriorityLayout, Hardware::WriteOnly, 0>::Write(
                ShprBase + Index, Registers::SCB::PriorityLayout {.Priority = Priority4Bit});



        }

        // Enable dedicated MemManage, BusFault, and UsageFault handlers (prevents HardFault escalation).
        static constexpr void EnableConfigurableFaults() noexcept
        {
            SHCSR::Modify([](Registers::SCB::SHCSRLayout& R)
            {
                R.MemFaultEn = 1;
                R.BusFaultEn = 1;
                R.UsgFaultEn = 1;
            });
        }

        static constexpr void SetVectorTableAddress(ESTD::uintptr_t Address) noexcept
        {
            VTOR::Write(Registers::SCB::VTORLayout{.TableOffset = static_cast<ESTD::uint32>(Address)});
            asm volatile("dsb 0xF\n\tisb 0xF" ::: "memory");
        }

    };
}
