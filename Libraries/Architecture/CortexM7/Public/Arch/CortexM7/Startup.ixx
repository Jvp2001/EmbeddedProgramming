module;
#include <ESTD/Macros.h>
export module Arch.CortexM7:Startup;
import ESTD;

export extern "C"
{
    // Linker script symbols (only their addresses matter)
    extern ESTD::uint32 LD_StackTop;
    extern const ESTD::uint32 LD_DataLoad;
    extern ESTD::uint32 LD_DataStart;
    extern ESTD::uint32 LD_DataEnd;
    extern ESTD::uint32 LD_BssStart;
    extern ESTD::uint32 LD_BssEnd;

    using InitFn = void (*)();
    extern const InitFn InitArrayStart[];
    extern const InitFn InitArrayEnd[];

    extern const ESTD::uint32 LD_VectorTable;

    void Reset_Handler() noexcept;
}
