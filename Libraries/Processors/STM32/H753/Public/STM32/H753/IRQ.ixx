//
// Created by mirror on 28/12/2026.
//

export module STM32.H753:IRQ;
import ESTD;

export namespace STM32::H753
{
    enum class IRQ : ESTD::uint16
    {
        Wwdg = 0, // Window WatchDog interrupt
        PvdAvd = 1, // PVD/AVD through EXTI Line detection
        TampStamp = 2, // Tamper and TimeStamp through EXTI Line
        RtcWkup = 3, // RTC Wakeup through EXTI Line
        Flash = 4, // FLASH global interrupt
        Rcc = 5, // RCC global interrupt
        Exti0 = 6, // EXTI Line 0 interrupt
        Exti1 = 7, // EXTI Line 1 interrupt
        Exti2 = 8, // EXTI Line 2 interrupt
        Exti3 = 9, // EXTI Line 3 interrupt
        Exti4 = 10, // EXTI Line 4 interrupt
        Dma1Stream0 = 11, // DMA1 Stream 0 global interrupt
        Dma1Stream1 = 12, // DMA1 Stream 1 global interrupt
        Dma1Stream2 = 13, // DMA1 Stream 2 global interrupt
        Dma1Stream3 = 14, // DMA1 Stream 3 global interrupt
        Dma1Stream4 = 15, // DMA1 Stream 4 global interrupt
        Dma1Stream5 = 16, // DMA1 Stream 5 global interrupt
        Dma1Stream6 = 17, // DMA1 Stream 6 global interrupt
        Adc = 18, // ADC1 and ADC2 global interrupts
        Fdcan1It0 = 19, // FDCAN1 interrupt line 0
        Fdcan2It0 = 20, // FDCAN2 interrupt line 0
        Fdcan1It1 = 21, // FDCAN1 interrupt line 1
        Fdcan2It1 = 22, // FDCAN2 interrupt line 1
        Exti9_5 = 23, // External Line [9:5] interrupts
        Tim1Brk = 24, // TIM1 Break interrupt
        Tim1Up = 25, // TIM1 Update interrupt
        Tim1TrgCom = 26, // TIM1 Trigger and Commutation interrupt
        Tim1Cc = 27, // TIM1 Capture Compare interrupt
        Tim2 = 28, // TIM2 global interrupt
        Tim3 = 29, // TIM3 global interrupt
        Tim4 = 30, // TIM4 global interrupt
        I2c1Ev = 31, // I2C1 Event interrupt
        I2c1Er = 32, // I2C1 Error interrupt
        I2c2Ev = 33, // I2C2 Event interrupt
        I2c2Er = 34, // I2C2 Error interrupt
        Spi1 = 35, // SPI1 global interrupt
        Spi2 = 36, // SPI2 global interrupt
        Usart1 = 37, // USART1 global interrupt
        Usart2 = 38, // USART2 global interrupt
        Usart3 = 39, // USART3 global interrupt
        Exti15_10 = 40, // External Line [15:10] interrupts
        RtcAlarm = 41, // RTC Alarm (A and B) through EXTI Line
        Tim8BrkTim12 = 43, // TIM8 Break and TIM12 global interrupts
        Tim8UpTim13 = 44, // TIM8 Update and TIM13 global interrupts
        Tim8TrgComTim14 = 45, // TIM8 Trigger/Commutation and TIM14 global interrupts
        Tim8Cc = 46, // TIM8 Capture Compare interrupt
        Dma1Stream7 = 47, // DMA1 Stream 7 interrupt
        Fmc = 48, // FMC global interrupt
        Sdmmc1 = 49, // SDMMC1 global interrupt
        Tim5 = 50, // TIM5 global interrupt
        Spi3 = 51, // SPI3 global interrupt
        Uart4 = 52, // UART4 global interrupt
        Uart5 = 53, // UART5 global interrupt
        Tim6Dac = 54, // TIM6 global and DAC1&2 underrun error interrupts
        Tim7 = 55, // TIM7 global interrupt
        Dma2Stream0 = 56, // DMA2 Stream 0 global interrupt
        Dma2Stream1 = 57, // DMA2 Stream 1 global interrupt
        Dma2Stream2 = 58, // DMA2 Stream 2 global interrupt
        Dma2Stream3 = 59, // DMA2 Stream 3 global interrupt
        Dma2Stream4 = 60, // DMA2 Stream 4 global interrupt
        Eth = 61, // Ethernet global interrupt
        EthWkup = 62, // Ethernet Wakeup through EXTI line
        FdcanCal = 63, // FDCAN Calibration unit interrupt
        Dma2Stream5 = 68, // DMA2 Stream 5 global interrupt
        Dma2Stream6 = 69, // DMA2 Stream 6 global interrupt
        Dma2Stream7 = 70, // DMA2 Stream 7 global interrupt
        Usart6 = 71, // USART6 global interrupt
        I2c3Ev = 72, // I2C3 event interrupt
        I2c3Er = 73, // I2C3 error interrupt
        OtgHsEp1Out = 74, // USB OTG HS End Point 1 Out global interrupt
        OtgHsEp1In = 75, // USB OTG HS End Point 1 In global interrupt
        OtgHsWkup = 76, // USB OTG HS Wakeup through EXTI interrupt
        OtgHs = 77, // USB OTG HS global interrupt
        Dcmi = 78, // DCMI global interrupt
        Cryp = 79, // CRYP crypto global interrupt
        HashRng = 80, // Hash and RNG global interrupts
        Fpu = 81, // FPU global interrupt
        Uart7 = 82, // UART7 global interrupt
        Uart8 = 83, // UART8 global interrupt
        Spi4 = 84, // SPI4 global interrupt
        Spi5 = 85, // SPI5 global interrupt
        Spi6 = 86, // SPI6 global interrupt
        Sai1 = 87, // SAI1 global interrupt
        Ltdc = 88, // LTDC global interrupt
        LtdcEr = 89, // LTDC Error global interrupt
        Dma2d = 90, // DMA2D global interrupt
        Sai2 = 91, // SAI2 global interrupt
        QuadSpi = 92, // QuadSPI global interrupt
        LpTim1 = 93, // LPTIM1 global interrupt
        Cec = 94, // HDMI-CEC global interrupt
        I2c4Ev = 95, // I2C4 Event interrupt
        I2c4Er = 96, // I2C4 Error interrupt
        SpdifRx = 97, // SPDIF-RX global interrupt
        OtgFsEp1Out = 98, // USB OTG FS End Point 1 Out global interrupt
        OtgFsEp1In = 99, // USB OTG FS End Point 1 In global interrupt
        OtgFsWkup = 100, // USB OTG FS Wakeup through EXTI interrupt
        OtgFs = 101, // USB OTG FS global interrupt
        Dmamux1Ovr = 102, // DMAMUX1 Overrun interrupt
        Hrtim1Master = 103, // HRTIM1 Master Timer global interrupt
        Hrtim1TimA = 104, // HRTIM1 Timer A global interrupt
        Hrtim1TimB = 105, // HRTIM1 Timer B global interrupt
        Hrtim1TimC = 106, // HRTIM1 Timer C global interrupt
        Hrtim1TimD = 107, // HRTIM1 Timer D global interrupt
        Hrtim1TimE = 108, // HRTIM1 Timer E global interrupt
        Hrtim1Flt = 109, // HRTIM1 Fault global interrupt
        Dfsdm1Flt0 = 110, // DFSDM1 Filter 0 global interrupt
        Dfsdm1Flt1 = 111, // DFSDM1 Filter 1 global interrupt
        Dfsdm1Flt2 = 112, // DFSDM1 Filter 2 global interrupt
        Dfsdm1Flt3 = 113, // DFSDM1 Filter 3 global interrupt
        Sai3 = 114, // SAI3 global interrupt
        Swpmi1 = 115, // Serial Wire Interface 1 global interrupt
        Tim15 = 116, // TIM15 global interrupt
        Tim16 = 117, // TIM16 global interrupt
        Tim17 = 118, // TIM17 global interrupt
        MdiosWkup = 119, // MDIOS Wakeup interrupt
        Mdios = 120, // MDIOS global interrupt
        Jpeg = 121, // JPEG global interrupt
        Mdma = 122, // MDMA global interrupt
        Sdmmc2 = 124, // SDMMC2 global interrupt
        Hsem1 = 125, // HSEM1 global interrupt
        Adc3 = 127, // ADC3 global interrupt
        Dmamux2Ovr = 128, // DMAMUX2 Overrun interrupt
        BdmaChannel0 = 129, // BDMA Channel 0 global interrupt
        BdmaChannel1 = 130, // BDMA Channel 1 global interrupt
        BdmaChannel2 = 131, // BDMA Channel 2 global interrupt
        BdmaChannel3 = 132, // BDMA Channel 3 global interrupt
        BdmaChannel4 = 133, // BDMA Channel 4 global interrupt
        BdmaChannel5 = 134, // BDMA Channel 5 global interrupt
        BdmaChannel6 = 135, // BDMA Channel 6 global interrupt
        BdmaChannel7 = 136, // BDMA Channel 7 global interrupt
        Comp = 137, // COMP1 and COMP2 global interrupts
        LpTim2 = 138, // LPTIM2 global interrupt
        LpTim3 = 139, // LPTIM3 global interrupt
        LpTim4 = 140, // LPTIM4 global interrupt
        LpTim5 = 141, // LPTIM5 global interrupt
        LpUart1 = 142, // LPUART1 global interrupt
        Crs = 144, // Clock Recovery System global interrupt
        Ecc = 145, // ECC diagnostic global interrupt
        Sai4 = 146, // SAI4 global interrupt
        WakeupPin = 149 // Interrupt for all 6 wake-up pins
    };

    static_assert(ESTD::Enum<STM32::H753::IRQ>);
    static_assert(ESTD::UnsignedIntegral<ESTD::UnderlyingType_T<STM32::H753::IRQ>>);
    static_assert(ESTD::UnsignedIntegral<unsigned short>);
} // namespace STM32::H753
