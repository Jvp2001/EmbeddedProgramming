#include <ESTD/Macros.h>
import ESTD;
import Arch.CortexM7;

extern "C" int main() noexcept;

extern "C"
{
// Optional hook for clocks, external RAM etc. Runs before .data/.bss
// are set up, so it must not rely on global variables.
WEAK void SystemEarlyInit() noexcept {}

NORETURN void Default_Handler() noexcept
{
    for (;;)
    {
        asm volatile("bkpt #0\n\tnop");
    }
}

NORETURN USED void Reset_InitCPP() noexcept
{
    // FPU first, so everything after may use it
    Arch::CortexM7::SCB::EnableFPU();
    SystemEarlyInit();

    // Point VTOR at this table (needed after a bootloader jump)
    Arch::CortexM7::SCB::SetVectorTableAddress(LD_VectorTable);
    asm volatile("dsb\n\tisb");

    // Copy .data from Flash to SRAM
    const ESTD::uint32* Src = &LD_DataLoad;
    for (ESTD::uint32* Dest = &LD_DataStart; Dest < &LD_DataEnd; ++Dest)
    {
        *Dest = *Src++;
    }

    // Zero .bss
    for (ESTD::uint32* BSS = &LD_BssStart; BSS < &LD_BssEnd; ++BSS)
    {
        *BSS = 0;
    }

    // C++ global/static constructors
    for (const InitFn* Fn = InitArrayStart; Fn != InitArrayEnd; ++Fn)
    {
        (*Fn)();
    }

    main();

    for (;;)
    {
        asm volatile("bkpt #0\n\tnop");
    }
}

void Reset_Handler() noexcept
{
    asm volatile("ldr sp, =LD_StackTop \n\t"
                 "b   Reset_InitCPP    \n\t");
}
}