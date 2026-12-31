//
// Created by mirror on 26/12/2026.
//

export module Arch.CortexM7:SysTick;
import ESTD;
import Hardware;
import :SystemControlBlock;
import :VectorTable;
namespace Arch::CortexM7
{

     namespace Registers::SysTick
    {
        struct CSRLayout
        {
            [[= Hardware::BarrierAfter<Hardware::BarrierKind::InstSync>{}]] ESTD::uint32 Enable : 1;
            ESTD::uint32 TickInt : 1;
            ESTD::uint32 ClkSource : 1; // 0 = External, 1 = internal - processor clock (HCLK).
            [[= Hardware::Reserved{}]] ESTD::uint32 Reserved0 : 13;
            [[= Hardware::ReadOnly{}]] ESTD::uint32 CountFlag : 1;
            [[= Hardware::Reserved{}]] ESTD::uint32 Reserved1 : 15;
        };

        struct RVRLayout
        {
            ESTD::uint32 Reload : 24;
            [[= Hardware::Reserved{}]] ESTD::uint32 Reserved : 8;
        };

        struct CVRLayout
        {
            ESTD::uint32 Current : 24;
            [[= Hardware::Reserved{}]] ESTD::uint32 Reserved : 8;
        };

        struct Layout
        {
            static constexpr ESTD::uintptr_t Base{0xE000'E010};
            using CSR = Hardware::Register<CSRLayout, Hardware::ReadWrite, Base + 0x00>;
            using RVR = Hardware::Register<RVRLayout, Hardware::ReadWrite, Base + 0x04>;
            using CVR = Hardware::Register<CVRLayout, Hardware::ReadWrite, Base + 0x08>;

        };
    } // namespace Registers::SysTick

    export enum struct SysTickClockSource
    {
        External = 0,
        Internal
    };
    export struct SysTickInitSettings
    {
        ESTD::uint32 TicksPerIRQ;
        SysTickClockSource ClockSource;
    };

    export struct SysTick
    {
        static inline ESTD::uint64 TimeInMillisecondsSinceReset {};



        static constexpr auto Init(const SysTickInitSettings Settings) noexcept -> ESTD::Result<void>
        {
            using namespace Registers::SysTick;

            constexpr auto MaxReload = (1u << 24u) - 1u;
            if (Settings.TicksPerIRQ == 0 or Settings.TicksPerIRQ - 1u > MaxReload)
            {
                // Return domain error if reload exceeds 24-bit counter
                return ESTD::Error({.Domain = ESTD::ErrorDomain::Hardware, .Subsystem = 0, .Code = 1, .Message = "Systick reload out of range!"});
            }

            Layout::CSR::Write({});
            Layout::RVR::Write(RVRLayout{.Reload = Settings.TicksPerIRQ - 1u});
            Layout::CVR::Write(CVRLayout{.Current = 0});
            Layout::CSR::Write(CSRLayout{.Enable = 1, .TickInt = 1, .ClkSource = static_cast < ESTD::uint8>(Settings.ClockSource)});

            return {};

        }

        static constexpr auto DelayFor(ESTD::Chrono::Milliseconds MS) noexcept -> ESTD::Result<void>
        {
            ESTD::Chrono::SteadyTimer Timer {MS};
            while (not Timer)
            {

            }
            return {};

        }

        static constexpr auto GetMillisecondsSinceReset() noexcept //-> ESTD::Result<ESTD::Chrono::SteadyClock::TimePoint::Duration>
        {
            return ESTD::Result<ESTD::Chrono::SteadyClock::TimePoint::Duration>{ESTD::Chrono::SteadyClock::Now().TimeSinceEpoch()};
        }

    };
} // namespace Arch::CortexM7


template<>
void OnIRQ<Arch::CortexM7::CoreException::SysTick>() noexcept
{
    ESTD::Chrono::SteadyClock::Tick();
}