//
// Created by mirror on 29/12/2026.
//
#include <ESTD/Macros.h>
import Arch.CortexM7;
import Hardware;
import ESTD;
import STM32.H753;


// Instantiate the full 166-entry Cortex-M7 + STM32H753 vector table in Flash (.isr_vector).
// Every CoreException and STM32::H753::Irq enumerator is automatically bound via C++26 reflection
// to &Arch::CortexM7::OnIrq<Line> (falling back to Default_Handler if unspecialized).

RETAINED_USED_SECTION(".isr_vector")
extern Arch::CortexM7::VectorTable<STM32::H753::IRQ> GlobalVectorTable
{
        &LD_StackTop,
        &Reset_Handler,

};
