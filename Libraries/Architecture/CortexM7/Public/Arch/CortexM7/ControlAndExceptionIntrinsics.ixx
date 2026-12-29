//
// Created by mirror on 26/12/2026.
//
module;
#include <ESTD/Macros.h>
export module Arch.CortexM7:ControlAndExceptionIntrinsics;
import ESTD;
import Hardware;

export namespace Arch::CortexM7
{
    FORCEINLINE void EnableIRQ() noexcept
    {
        asm volatile("cpsie i" ::: "memory");
    }
    FORCEINLINE void DisableIRQ() noexcept
    {
        asm volatile("cpsid i" ::: "memory");
    }

    FORCEINLINE void WaitForIRQ() noexcept
    {
        asm volatile("dsb 0xF\n\twfi" ::: "memory");
    }

    FORCEINLINE void SendEvent() noexcept
    {
        asm volatile("dsb 0xF\n\tsev" ::: "memory");
    }

    FORCEINLINE auto GetPrimask() noexcept -> ESTD::uint32_t
    {
        ESTD::uint32 Val;
        asm volatile("mrs %0, PRIMASK" : "=r"(Val));
        return Val;
    }


    // RAII Critical Section (restores prior PRIMASK state on scope exit)
    class CriticalSection
    {
    public:
        FORCEINLINE CriticalSection() noexcept
            : PrevPrimask(GetPrimask())
        {
            DisableIRQ();
        }

        FORCEINLINE ~CriticalSection() noexcept
        {
            asm volatile("msr primask, %0" ::  "r"(PrevPrimask) : "memory");
        }

        CriticalSection(const CriticalSection&) = delete;
        CriticalSection& operator=(const CriticalSection&) = delete;


    private:
        ESTD::uint32 PrevPrimask {};

    };

}
