module;

#include <cstddef>
#include <cstdint>

export module ESTD:BaseTypes;

export namespace ESTD
{
    using uint8     = std::uint8_t;
    using uint8_t   = std::uint8_t;
    using uint16    = std::uint16_t;
    using uint16_t  = std::uint16_t;
    using uint32    = std::uint32_t;
    using uint32_t  = std::uint32_t;
    using uint64    = std::uint64_t;
    using uint64_t  = std::uint64_t;

    using int8      = std::int8_t;
    using int8_t    = std::int8_t;
    using int16     = std::int16_t;
    using int16_t   = std::int16_t;
    using int32     = std::int32_t;
    using int32_t   = std::int32_t;
    using int64     = std::int64_t;
    using int64_t   = std::int64_t;

    using float32   = float;
    using float32_t = float;
    using float64   = double;
    using float64_t = double;

    using size_t    = std::size_t;
    using ptrdiff   = std::ptrdiff_t;
    using ptrdiff_t = std::ptrdiff_t;
    using uintptr   = std::uintptr_t;
    using uintptr_t = std::uintptr_t;
    using intptr    = std::intptr_t;
    using intptr_t  = std::intptr_t;
    using nullptr_t = std::nullptr_t;
} // namespace ESTD
