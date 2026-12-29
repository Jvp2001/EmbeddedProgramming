module;

#include <cstddef>
#include <cstdint>

export module ESTD:BaseTypes;


export using float32 = float;
export using float32_t = float;
export using float64 = double;
export using float64_t = double;

export namespace ESTD
{
    using uint8 = ::uint8_t;
    using uint8_t = ::uint8_t;
    using uint16 = ::uint16_t;
    using uint16_t = ::uint16_t;
    using uint32 = ::uint32_t;
    using uint32_t = ::uint32_t;
    using uint64 = ::uint64_t;
    using uint64_t = ::uint64_t;

    using int8 = int8_t;
    using int8_t = int8_t;
    using int16 = int16_t;
    using int16_t = int16_t;
    using int32 = int32_t;
    using int32_t = int32_t;
    using int64 = int64_t;
    using int64_t = int64_t;

    using float32 = float;
    using float32_t = float;
    using float64 = double;
    using float64_t = double;

    using size_t = std::size_t;
    using ptrdiff = std::ptrdiff_t;
    using ptrdiff_t = std::ptrdiff_t;
    using uintptr = std::uintptr_t;
    using uintptr_t = std::uintptr_t;
    using intptr = std::intptr_t;
    using intptr_t = std::intptr_t;
    using nullptr_t = std::nullptr_t;
} // namespace ESTD

// Global short names, as plain aliases of the ESTD ones.
export using uint8 = ESTD::uint8;
export using uint16 = ESTD::uint16;
export using uint32 = ESTD::uint32;
export using uint64 = ESTD::uint64;
export using int8 = ESTD::int8;
export using int16 = ESTD::int16;
export using int32 = ESTD::int32;
export using int64 = ESTD::int64;
export using uintptr = ESTD::uintptr;
export using intptr = ESTD::intptr;
export using ptrdiff = ESTD::ptrdiff;
