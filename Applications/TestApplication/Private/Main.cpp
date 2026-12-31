//
// Created by mirror on 29/12/2026.
//


import ESTD;
import Hardware;
import STM32.H753;
#include "ESTD/Macros.h"

using GreenLED = STM32::H753::GPIOPin<STM32::H753::GPIOB, STM32::Common::GPIO::PinID::Pin0>;
using YellowLED = STM32::H753::GPIOPin<STM32::H753::GPIOE, STM32::Common::GPIO::PinID::Pin1>;
using RedLED = STM32::H753::GPIOPin<STM32::H753::GPIOB, STM32::Common::GPIO::PinID::Pin14>;

enum struct ActiveLED
{
    Red,
    Yellow,
    Green
};
extern "C" int main() noexcept
{
    // Arch::CortexM7::SysTick::Init({64'000'000, Arch::CortexM7::SysTickClockSource::Internal});

    ESTD::int32_t Value = 1;
    STM32::Common::GPIO::ConfigurePins<GreenLED, YellowLED, RedLED>(
            STM32::H753::GPIOPinConfig{.Mode = STM32::Common::GPIO::PinMode::Output,
                                       .Type = STM32::H753::GPIOOutputMode::PushPull,
                                       .Speed = STM32::Common::GPIO::PinSpeed::Low});
    ActiveLED LED = ActiveLED::Red;
    while (true)
    {
        switch (LED)
        {
            case ActiveLED::Red:
                RedLED::High();
                YellowLED::Low();
                GreenLED::Low();
                LED = ActiveLED::Yellow;
                break;
            case ActiveLED::Yellow:
                RedLED::Low();
                YellowLED::High();
                GreenLED::Low();
                LED = ActiveLED::Green;
                break;
            case ActiveLED::Green:
                RedLED::Low();
                YellowLED::Low();
                GreenLED::High();
                LED = ActiveLED::Red;
                break;
        }
        // ~300-500 ms delay at 64 MHz (asm volatile prevents -O2/-O3 from deleting the loop)
        for (volatile ESTD::uint32_t Delay = 0U; Delay < 4'000'000U; ++Delay)
        {
            asm volatile("nop");
        }
    }


    return 0;
}
