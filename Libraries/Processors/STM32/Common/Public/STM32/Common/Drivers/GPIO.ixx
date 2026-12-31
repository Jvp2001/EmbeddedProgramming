//
// Created by mirror on 30/12/2026.
//

export module STM32.Common:GPIO;
import ESTD;
import Hardware;
namespace STM32::Common::Registers::GPIO
{
    struct Pin2BitLayout
    {
        ESTD::uint32 Pin0 : 2;
        ESTD::uint32 Pin1 : 2;
        ESTD::uint32 Pin2 : 2;
        ESTD::uint32 Pin3 : 2;
        ESTD::uint32 Pin4 : 2;
        ESTD::uint32 Pin5 : 2;
        ESTD::uint32 Pin6 : 2;
        ESTD::uint32 Pin7 : 2;
        ESTD::uint32 Pin8 : 2;
        ESTD::uint32 Pin9 : 2;
        ESTD::uint32 Pin10 : 2;
        ESTD::uint32 Pin11 : 2;
        ESTD::uint32 Pin12 : 2;
        ESTD::uint32 Pin13 : 2;
        ESTD::uint32 Pin14 : 2;
        ESTD::uint32 Pin15 : 2;
    };

    using ModeRLayout = Pin2BitLayout;
    using OutputSpeedLayout = Pin2BitLayout;
    using PullUpDownLayout = Pin2BitLayout;

    struct OTyperLayout
    {
        ESTD::uint32 Pins : 16;
        [[= Hardware::Reserved{}]] ESTD::uint32 Reserved : 16;
    };
    struct IDRLayout
    {
        [[= Hardware::ReadOnly{}]] ESTD::uint32 Pins : 16;
        [[= Hardware::Reserved{}]] ESTD::uint32 Reserved : 16;
    };
    using ODRLayout = OTyperLayout;
    struct BSSRLayout
    {
        ESTD::uint32 SetBits : 16;
        ESTD::uint32 ResetBits : 16;
    };


    struct AlternateFunctionLayout
    {
        ESTD::uint32 AlternateFunction0 : 4;
        ESTD::uint32 AlternateFunction1 : 4;
        ESTD::uint32 AlternateFunction2 : 4;
        ESTD::uint32 AlternateFunction3 : 4;
        ESTD::uint32 AlternateFunction4 : 4;
        ESTD::uint32 AlternateFunction5 : 4;
        ESTD::uint32 AlternateFunction6 : 4;
        ESTD::uint32 AlternateFunction7 : 4;
    };

    static_assert(Hardware::RegisterLayout<AlternateFunctionLayout>);   // use your struct's name
} // namespace STM32::Common::Registers::GPIO
export namespace STM32::Common::GPIO
{
    enum struct PinMode : ESTD::uint32
    {
        Input = 0 << 0,
        Output = 1 << 0,
        AlternateFunction = 1 << 1,
        Analog = 1 << 2,
    };

    enum struct OutputType : ESTD::uint32
    {
        PushPull = 0 << 0,
        OpenDrain = 1 << 0,
    };

    enum struct PullMode : ESTD::uint32
    {
        None = 0 << 0,
        PullUp = 1 << 0,
        PullDown = 1 << 1,
    };

    enum struct PinSpeed : ESTD::uint32
    {
        Low = 0 << 0,
        Medium = 1 << 0,
        High = 1 << 1,
        VeryHigh = 1 << 2,
    };

    enum struct AlternateFunction : ESTD::uint32
    {
        AF0 = 0,
        AF1 = 1,
        AF2 = 2,
        AF3 = 3,
        AF4 = 4,
        AF5 = 5,
        AF6 = 6,
        AF7 = 7,
        AF8 = 8,
        AF9 = 9,
        AF10 = 10,
        AF11 = 11,
        AF12 = 12,
        AF13 = 13,
        AF14 = 14,
        AF15 = 15,
    };

    enum struct PinID : ESTD::uint8
    {
        Pin0 = 0,
        Pin1,
        Pin2,
        Pin3,
        Pin4,
        Pin5,
        Pin6,
        Pin7,
        Pin8,
        Pin9,
        Pin10,
        Pin11,
        Pin12,
        Pin13,
        Pin14,
        Pin15
    };


    enum struct PinState: ESTD::uint8
    {
        Low,
        High
    };

    template<typename AF>
    concept ConvertibleToAlternateFunction = ESTD::SameUnderlyingEnum<AF, AlternateFunction>;

    template<ConvertibleToAlternateFunction AF>
    struct PinConfig
    {
        PinMode Mode{PinMode::Input};
        OutputType Type{OutputType::PushPull};
        PinSpeed Speed{PinSpeed::Low};
        PullMode Pull{PullMode::None};
        AF AlternateFunc{static_cast<AF>(0)};
    };

    /**
* @brief Represents an entire 16-pin hardware GPIO peripheral block on the MCU (e.g., GPIOA, GPIOB).
*
* Models the physical silicon register bank located at @p BaseAddr + register offset.
* Defined once per microcontroller family/variant in the chip library (e.g., @c STM32.H753).
*
* @par Comparison: GpioPort vs. GpioPinGroup
* | Feature | GpioPort<BaseAddr> | GpioPinGroup<Port, Pins...> |
* | :--- | :--- | :--- |
* | **What it models** | Physical silicon peripheral block at `0x5802'0000` + offset | Logical subset of pins belonging to one bus or function |
* | **Where it is defined** | Once per MCU in the chip library (`STM32.H753`) | Per board / driver in your BSP (`BoardPinout.ixx`) |
* | **Pins known** | All 16 pins (`Pin0`..`Pin15`)—passed at every call site | Pre-bound to specific `Pins...` (e.g., `Pin5, Pin6, Pin7`) |
* | **Call-site syntax** | `GPIOA::SetHigh<PinId::Pin5, PinId::Pin6>()` | `Spi1BusPins::High()` (pins do not need to be repeated) |
* | **Driver injection** | No (does not bind which pins belong to a peripheral) | **Yes** (passable as a template type to generic drivers) |
*
* @tparam BaseAddr Memory-mapped base address of the GPIO port peripheral.
* @tparam AF Alternate function enumeration type for the target MCU.
*
* @see Pin
* @see PinGroup
*/

    template<ESTD::uintptr_t BaseAddress, Hardware::ClockGate ClockPolicy = Hardware::NoClockControl>
    struct Port
    {
    private:
        static consteval auto IndexOf(PinID ID) -> ESTD::UnderlyingType_T<PinID>
        {
            return static_cast<ESTD::UnderlyingType_T<PinID>>(ID);
        }


        template<PinID...Pins>
        requires(sizeof...(Pins) > 0) and ((IndexOf(Pins) < 16) and ...)
        static auto consteval GetPinMask()
        {
            return ((ESTD::uint16{1} << IndexOf(Pins)) or ...);
        }

        static constexpr auto EnableClock() noexcept -> void
        {
            ClockPolicy::EnableClock();
        }
    public:


        template<ConvertibleToAlternateFunction AF = AlternateFunction, PinID... Pins>
            requires(sizeof...(Pins) > 0) and ((IndexOf(Pins) < 16) and ...)

        static constexpr auto ConfigurePins(PinConfig<AF> Config) noexcept -> void
        {

            //Ensure peripheral bus clock is enabled and synchronised first.
            EnableClock();

            
            constexpr ESTD::uint16 PinMask = ESTD::uint16{1} << (IndexOf(Pins) or ...);
            OTYPER::Modify(
                    [&](Registers::GPIO::OTyperLayout& Layout)
                    {
                        if (Config.Type == OutputType::OpenDrain)
                        {
                            Layout.Pins or_eq PinMask;
                        }
                        else
                        {
                            Layout.Pins and_eq static_cast<ESTD::uint16>(compl PinMask);
                        }
                    });
            OSPEEDR::Modify(
                    [&](Registers::GPIO::OutputSpeedLayout& Layout)
                    {
                        ((Layout.[:ESTD::Meta::MembersOf<ESTD::RemoveCVRef_T<decltype(Layout)>>()[IndexOf(Pins)
                        ]:] = static_cast<ESTD::uint32>(Config.Speed)),
                         ...);
                    });
            PUPDR::Modify(
                    [&](Registers::GPIO::PullUpDownLayout& Layout)
                    {
                        ((Layout.[:ESTD::Meta::MembersOf<ESTD::RemoveCVRef_T<decltype(Layout)>>()[IndexOf(Pins)
                        ]:] = static_cast<ESTD::uint32>(Config.Pull)),
                         ...);
                    });

            if (Config.Mode == PinMode::AlternateFunction)
            {
                if constexpr (((IndexOf(Pins) < 8) or ...))
                {
                    AFRL::Modify(
                            [&](Registers::GPIO::AlternateFunctionLayout& Layout)
                            {
                                template for (constexpr auto Pin : {Pins...})
                                {
                                    if constexpr (IndexOf(Pin) >= 8)
                                    {

                                            Layout.[:ESTD::Meta::MembersOf<ESTD::RemoveCVRef_T<decltype(Layout)>>()[IndexOf(Pin) - 8
                                            ]:] = static_cast<ESTD::uint32>(Config.AlternateFunc);

                                    }
                                }
                            });
                }
            }

            MODER::Modify(
                    [&](Registers::GPIO::ModeRLayout& Layout)
                    {
                        ((Layout.[:ESTD::Meta::MembersOf<ESTD::RemoveCVRef_T<decltype(Layout)>>()[IndexOf(Pins)
                        ]:] = static_cast<ESTD::uint32>(Config.Mode)) or ...);
                    });
        }

        template <PinID... Pins>
        requires(sizeof...(Pins) > 0) and ((IndexOf(Pins) < 16) and ...)
        static constexpr auto SetHigh() noexcept
        {
            BSSR::Write({.SetBits = GetPinMask<Pins...>(), .ResetBits = 0});
        }
     template <PinID... Pins>
        requires(sizeof...(Pins) > 0) and ((IndexOf(Pins) < 16) and ...)
        static constexpr auto SetLow() noexcept
        {
            BSSR::Write({.SetBits = 0, .ResetBits = GetPinMask<Pins...>()});
        }

        template <PinID Pin>
        requires (ESTD::ToUnderlyingType(Pin) < 16)
        static constexpr auto Read() noexcept -> bool
        {
            return IDR::Read().Pins() bitand 1u << ESTD::ToUnderlyingType(Pin) not_eq 0;
        }
        template <PinID Pin>
        requires (ESTD::ToUnderlyingType(Pin) < 16)
        static constexpr auto Toggle() noexcept -> void
        {
            return IsLow<Pin>() ?
                SetHigh<Pin>() : SetLow<Pin>();

        }

        template <PinID Pin1, PinID... Pins>
        requires ((sizeof...(Pins) > 0) and ((ESTD::ToUnderlyingType(Pins) < 16) and ...))
        static constexpr auto Toggle()
        {
            Toggle<Pin1>();
             template for (constexpr auto Pin : {Pins...})
             {
                 Toggle<Pin>();
             }
        }

        template <PinID Pin>
        requires (ESTD::ToUnderlyingType(Pin) < 16)
        static constexpr auto IsHigh()
        {
            return ODR::Read().Pins bitand 1u << ESTD::ToUnderlyingType(Pin) not_eq 0;
        }
        template <PinID Pin>
        requires (ESTD::ToUnderlyingType(Pin) < 16)
        static constexpr auto IsLow()
        {
            return not IsHigh<Pin>();
        }



    private:
        using MODER = Hardware::Register<Registers::GPIO::ModeRLayout, Hardware::ReadWrite, BaseAddress + 0x00>;
        using OTYPER = Hardware::Register<Registers::GPIO::OTyperLayout, Hardware::ReadWrite, BaseAddress + 0x04>;
        using OSPEEDR = Hardware::Register<Registers::GPIO::OutputSpeedLayout, Hardware::ReadWrite, BaseAddress + 0x08>;
        using PUPDR = Hardware::Register<Registers::GPIO::PullUpDownLayout, Hardware::ReadWrite, BaseAddress + 0x0C>;
        using IDR = Hardware::Register<Registers::GPIO::IDRLayout, Hardware::ReadOnly, BaseAddress + 0x10>;
        using ODR = Hardware::Register<Registers::GPIO::ODRLayout, Hardware::ReadWrite, BaseAddress + 0x14>;
        using BSSR = Hardware::Register<Registers::GPIO::BSSRLayout, Hardware::WriteOnly, BaseAddress + 0x18>;
        using AFRL =
                Hardware::Register<Registers::GPIO::AlternateFunctionLayout, Hardware::ReadWrite, BaseAddress + 0x20>;
        using AFRH =
                Hardware::Register<Registers::GPIO::AlternateFunctionLayout, Hardware::ReadWrite, BaseAddress + 0x24>;
    };


    template <typename TPort, PinID ID, ConvertibleToAlternateFunction AF = AlternateFunction>
    requires (ESTD::ToUnderlyingType(ID) <= 15)
    struct Pin
    {
         static constexpr auto Configure(PinConfig<AF> Config)
         {
             TPort::template ConfigurePins<AF, ID>(Config);
         }
        static constexpr auto High() noexcept
         {
             TPort::template SetHigh<ID>();
         }
        static constexpr auto Low() noexcept
         {
             TPort::template SetLow<ID>();
         }

        static constexpr auto Read() noexcept
         {
             return TPort::template Read<ID>();
         }

        static constexpr auto Write(PinState State) noexcept -> void
         {
             State == PinState::High ?  High() : Low();
         }

        static constexpr  auto Toggle() noexcept
         {
             TPort::template Toggle<ID>();
         }

        static constexpr  auto IsHigh() noexcept -> bool
         {
             return TPort::template IsHigh<ID>();
         }

        static constexpr  auto IsLow() noexcept -> bool
         {
             return TPort::template IsLow<ID>();
         }

    };

    template<typename TPort, ConvertibleToAlternateFunction AF = AlternateFunction, PinID...Pins>
     requires(sizeof...(Pins) > 0) and (( ESTD::ToUnderlyingType(Pins) < 16) and ...)
    struct PinGroup
    {
        static constexpr auto Configure(PinConfig<AF> Config)
        {
            TPort::template ConfigurePins<Pins...>(Config);
        }
        static constexpr auto High() noexcept
        {
            TPort::template SetHigh<Pins...>();
        }
        static constexpr auto Low() noexcept
        {
            TPort::template SetLow<Pins...>();
        }

    };


    template <typename T, typename  AF = AlternateFunction>
    concept ConfigurablePinOrGroup = requires(PinConfig<AF> Config)
    {
        T::Configure(Config);
    };

    template <ConfigurablePinOrGroup... PinOrGroups, ConvertibleToAlternateFunction AF = AlternateFunction>
    requires (sizeof...(PinOrGroups) > 0)
    constexpr auto ConfigurePins(PinConfig<AF> Config) noexcept -> void
    {
        (PinOrGroups::Configure(Config), ...);
    }





} // namespace STM32::Common::GPIO
