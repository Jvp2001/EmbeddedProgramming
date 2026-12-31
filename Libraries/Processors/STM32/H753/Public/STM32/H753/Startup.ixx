//
// Created by mirror on 29/12/2026.
//

export module STM32.H753:Startup;
import ESTD;
import :IRQ;
import Arch.CortexM7;
extern "C" Arch::CortexM7::VectorTable<STM32::H753::IRQ> GlobalVectorTable;
