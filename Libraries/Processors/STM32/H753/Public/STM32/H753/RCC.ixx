//
// Created by mirror on 31/12/2026.
//

export module STM32.H753:RCC;
import ESTD;
import Hardware;

namespace STM32::H753::Registers::RCC
{
        // BarrierAfter<DataSync> drains the Cortex-M7 write buffer so the peripheral
        // clock is guaranteed active before the next MMIO register write executes.
        struct [[=Hardware::BarrierAfter{}]] AHB4ENRLayout
        {
            ESTD::uint32 GPIOAEN   : 1; // Bit 0
            ESTD::uint32 GPIOBEN   : 1; // Bit 1
            ESTD::uint32 GPIOCEN   : 1; // Bit 2
            ESTD::uint32 GPIODEN   : 1; // Bit 3
            ESTD::uint32 GPIOEEN   : 1; // Bit 4
            ESTD::uint32 GPIOFEN   : 1; // Bit 5
            ESTD::uint32 GPIOGEN   : 1; // Bit 6
            ESTD::uint32 GPIOHEN   : 1; // Bit 7
            ESTD::uint32 GPIOIEN   : 1; // Bit 8
            ESTD::uint32 GPIOJEN   : 1; // Bit 9
            ESTD::uint32 GPIOKEN   : 1; // Bit 10
            [[=Hardware::Reserved{}]] ESTD::uint32 Reserved1 : 5;
            ESTD::uint32 CRCEN     : 1; // Bit 16
            [[=Hardware::Reserved{}]] ESTD::uint32 Reserved2 : 2;
            ESTD::uint32 BDMAEN    : 1; // Bit 19
            [[=Hardware::Reserved{}]] ESTD::uint32 Reserved3 : 1;
            ESTD::uint32 ADC3EN    : 1; // Bit 21
            [[=Hardware::Reserved{}]] ESTD::uint32 Reserved4 : 2;
            ESTD::uint32 HSEM1EN   : 1; // Bit 24
            ESTD::uint32 BKPRAMEN  : 1; // Bit 25
            [[=Hardware::Reserved{}]] ESTD::uint32 Reserved5 : 6;
        };

    static_assert(Hardware::RegisterLayout<Registers::RCC::AHB4ENRLayout> == true);

    }

export namespace STM32::H753
{
    enum struct AHB4Peripheral : ESTD::uint8
    {
        GPIOAEN,
        GPIOBEN,
        GPIOCEN,
        GPIODEN,
        GPIOEEN,
        GPIOFEN,
        GPIOGEN,
        GPIOHEN,
        GPIOIEN,
        GPIOJEN,
        GPIOKEN,
        CRCEN,
        BDMAEN,
        ADC3EN,
        HSEM1EN,
        BKPRAMEN
    };

    struct RCC
    {
        static constexpr ESTD::uintptr_t BaseAddress = 0x5802'4400;
        using AHB4ENR = Hardware::Register<Registers::RCC::AHB4ENRLayout, Hardware::ReadWrite, BaseAddress + 0xE0>;

        template <AHB4Peripheral Peripheral>
       // requires(ESTD::CopyConstructible<decltype(Peripheral)>)
        static consteval auto FindAHB4Member() -> ESTD::Meta::Info
        {
            constexpr auto TargetName = ESTD::Meta::EnumItemName(Peripheral);

            template for (constexpr auto Member : ESTD::Meta::MembersOf<Registers::RCC::AHB4ENRLayout>())
            {
                if constexpr (not ESTD::Meta::HasAnnotation<Hardware::Reserved>(Member))
                {
                    if constexpr (ESTD::Meta::IdentifierOf(Member) == TargetName)
                    {
                        return Member;
                    }
                }
            }
            return ESTD::Meta::Info{};
        }

        template <AHB4Peripheral... Peripherals>
        requires(sizeof...(Peripherals) > 0)
        static auto Enable() noexcept -> void
        {
            AHB4ENR::Modify([](Registers::RCC::AHB4ENRLayout& Layout)
            {
                ((Layout.[:FindAHB4Member<Peripherals>():] = 1U), ...);
            });
        }
        template <AHB4Peripheral... Peripherals>
        requires(sizeof...(Peripherals) > 0)
        static auto Disable() noexcept -> void
        {
            AHB4ENR::Modify([](Registers::RCC::AHB4ENRLayout& Layout)
            {
                ((Layout.[:FindAHB4Member<Peripherals>():] = 0U), ...);
            });
        }

        // Satisfies Hardware::ClockGate cleanly using the public enum
        template <AHB4Peripheral... Peripherals>
        struct ClockGate
        {
            static auto EnableClock() noexcept -> void
            {
                Enable<Peripherals...>();
            }
        };
    };

}