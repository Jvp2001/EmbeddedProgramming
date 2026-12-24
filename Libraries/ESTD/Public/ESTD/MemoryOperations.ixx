//
// Created by mirror on 19/12/2026.
//

export module ESTD:MemoryOperations;
import :BaseTypes;
using ESTD::uint8_t;
using ESTD::uintptr_t;
using ESTD::uint8;
using ESTD::size_t;

extern "C" void* memcpy(void* __restrict Destination, const void* __restrict Source, ESTD::size_t Count)
{


    auto* Dest = static_cast<uint8_t*>(Destination);
    const auto* Src = static_cast<const uint8_t*>(Source);

    // Optional - word-alinged fast path (32-bit/64-bit word copy)
    constexpr ESTD::size_t WordSize = sizeof(uintptr_t);
    if (reinterpret_cast<uintptr_t>(Dest) % WordSize == 0 and reinterpret_cast<uintptr_t>(Src) % WordSize == 0)
    {
        auto* DW = reinterpret_cast<uintptr_t*>(Dest);
        const auto* SW = reinterpret_cast<const uintptr_t*>(Src);
        while (Count >= WordSize)
        {
            *DW++ = *SW++;
            Count -= WordSize;
        }

        Dest = reinterpret_cast<uint8*>(DW);
        Src = reinterpret_cast<const uint8*>(SW);
    }

    while (Count-- > 0)
    {
        *Dest++ = *Src++;
    }

    return Dest;
}

extern "C" void* memset(void* __restrict Destination, int Ch, ESTD::size_t Count)
{
    auto* Dest = static_cast<uint8_t*>(Destination);
    auto ByteVal = static_cast<uint8_t>(Ch);

    constexpr size_t WordSize = sizeof(uintptr_t);
    if (Count >= WordSize and reinterpret_cast<uintptr_t>(Dest) % WordSize == 0)
    {
        // Replicate byte_val into all bytes of a uintptr_t (e.g., 0xAA -> 0xAAAAAAAA)
        constexpr uintptr_t ByteBroadcast = compl uintptr_t{0} / 0xFFu;
        const uintptr_t WordVal = ByteBroadcast * ByteVal;

        auto* DW = reinterpret_cast<uintptr_t*>(Dest);
        while (Count >= WordSize)
        {
            *DW++ = WordVal;
            Count -= WordSize;
        }
        Dest = reinterpret_cast<uint8_t*>(DW);
    }

    // Remaining tail bytes
    while (Count-- > 0)
    {
        *Dest++ = ByteVal;
    }

    return Dest;
}


extern "C" void* memmove(void* Destination, const void* Source, ESTD::size_t Count)
{
    auto* Dest = static_cast<uint8_t*>(Destination);
    const auto* Src = static_cast<const uint8_t*>(Source);

    if (Dest == Src or Count == 0)
    {
        return Destination;
    }

    // 1. No overlap or dest is before src: copy forward (safe to use word-aligned path).
    if (Dest < Src or Dest >= static_cast<const uint8_t*>(Source) + Count)
    {
        return memcpy(Dest, Src, Count);
    }

    // 2. Overlapping with dest > src: copy backward so unread src bytes aren't clobbered
    Dest += Count;
    Src += Count;
    while (Count-- > 0)
    {
        *--Dest = *--Src;
    }

    return Dest;
}

extern "C" void* memset_explicit(void* Destination, int Ch, ESTD::size_t Count)
{
    volatile auto* Dest = static_cast<volatile uint8_t*>(Destination);
    const auto ByteVal = static_cast<uint8_t>(Ch);

    for (ESTD::size_t I{}; I < Count; ++I)
    {
        Dest[I] = ByteVal;
    }

    // Prevents GCC from reordering or eliminating the volatile stores across LTO
    __asm volatile("" : : "r"(Dest) : "memory");

    return Destination;
}


export namespace ESTD
{
    auto memcpy(void* __restrict Destination, const void* __restrict Source, ESTD::size_t Count) -> void*
    {
        return ::memcpy(Destination, Source, Count);
    }

    auto memset(void* __restrict Destination, int Ch, ESTD::size_t Count) -> void*
    {
        return ::memset(Destination, Ch, Count);
    }

    auto memmove(void* Destination, const void* Source, ESTD::size_t Count) -> void*
    {
        return ::memmove(Destination, Source, Count);
    }

    auto memset_explicit(void* Destination, int Ch, ESTD::size_t Count) -> void*
    {
        return ::memset_explicit(Destination, Ch, Count);
    }


    auto MemoryCopy(void* __restrict Destination, const void* __restrict Source, ESTD::size_t Count) -> void*
    {
        return ::memcpy(Destination, Source, Count);
    }

    auto MemorySet(void* __restrict Destination, uint8_t Value, ESTD::size_t Count) -> void*
    {
        return ::memset(Destination, Value, Count);
    }

    template<typename T>
    auto MemorySet(T* Destination, int Ch, ESTD::size_t Count) noexcept -> void
    {
        ::memset(static_cast<void*>(Destination), Ch, Count);
    }


    auto MemoryMove(void* Destination, const void* Source, ESTD::size_t Count) noexcept -> void*
    {
        return ::memmove(Destination, Source, Count);
    }

    auto MemSetExplicit(void* Destination, uint8_t Value, ESTD::size_t Count) noexcept -> void*
    {
        return ::memset_explicit(Destination, Value, Count);
    }
} // namespace ESTD
