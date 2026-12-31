//
// Created by mirror on 30/12/2026.
//

export module STM32.H753:GPIO;
import ESTD;
import STM32.Common;
import :RCC;
namespace STM32::H753::Detail
{
    inline constexpr ESTD::uintptr_t AHB4Base = 0x5802'0000;
    inline constexpr ESTD::uintptr_t PortStep = 0x0400;

    enum struct GPIOBank : ESTD::uint8
    {
        A = 0,
        B,
        C,
        D,
        E,
        F,
        G,
        H,
        I,
        J,
        K
    };

    consteval auto PortBaseOf(GPIOBank Bank) noexcept -> ESTD::uintptr_t
    {
        return AHB4Base + PortStep * static_cast<ESTD::uintptr_t>(Bank);
    }

    template <GPIOBank Bank, AHB4Peripheral... Peripherals>
    using Port = Common::GPIO::Port<PortBaseOf(Bank), RCC::ClockGate<Peripherals...>>;
} // namespace STM32::H753::Detail
export namespace STM32::H753
{
    using GPIOA = Detail::Port<Detail::GPIOBank::A, AHB4Peripheral::GPIOAEN>;
    using GPIOB = Detail::Port<Detail::GPIOBank::B, AHB4Peripheral::GPIOBEN>;
    using GPIOC = Detail::Port<Detail::GPIOBank::C, AHB4Peripheral::GPIOCEN>;
    using GPIOD = Detail::Port<Detail::GPIOBank::D, AHB4Peripheral::GPIODEN>;
    using GPIOE = Detail::Port<Detail::GPIOBank::E, AHB4Peripheral::GPIOEEN>;
    using GPIOF = Detail::Port<Detail::GPIOBank::F, AHB4Peripheral::GPIOFEN>;
    using GPIOG = Detail::Port<Detail::GPIOBank::G, AHB4Peripheral::GPIOGEN>;
    using GPIOH = Detail::Port<Detail::GPIOBank::H, AHB4Peripheral::GPIOHEN>;
    using GPIOI = Detail::Port<Detail::GPIOBank::I, AHB4Peripheral::GPIOIEN>;
    using GPIOJ = Detail::Port<Detail::GPIOBank::J, AHB4Peripheral::GPIOJEN>;
    using GPIOK = Detail::Port<Detail::GPIOBank::K, AHB4Peripheral::GPIOKEN>;


    enum struct AlternateFunction : ESTD::UnderlyingType_T<Common::GPIO::AlternateFunction>
    {

    };
    template <typename TPort>
    requires ESTD::AnyOf<TPort, GPIOA, GPIOB, GPIOC, GPIOD, GPIOE, GPIOF, GPIOG, GPIOH, GPIOI, GPIOJ, GPIOK>
    using kmiGPIOPortGroup = Common::GPIO::PinGroup<TPort>;
    template <typename TPort, Common::GPIO::PinID ID>
    requires ESTD::AnyOf<TPort, GPIOA, GPIOB, GPIOC, GPIOD, GPIOE, GPIOF, GPIOG, GPIOH, GPIOI, GPIOJ, GPIOK>
    using GPIOPin = Common::GPIO::Pin<TPort, ID>;

    using GPIOPinConfig = Common::GPIO::PinConfig<Common::GPIO::AlternateFunction>;
    using GPIOPinID = Common::GPIO::PinID;
    using GPIOPinSpeed = Common::GPIO::PinSpeed;
    using GPIOPinMode = Common::GPIO::PinMode;
    using GPIOOutputMode = Common::GPIO::OutputType;
    using GPIOPushPull = Common::GPIO::PullMode;

}
