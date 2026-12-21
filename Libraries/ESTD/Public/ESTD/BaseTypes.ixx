//
// Created by mirror on 16/12/2026.
//

export module ESTD:BaseTypes;


export using uint8 = __UINT8_TYPE__;
export using uint8_t = uint8;
export using uint16 = __UINT16_TYPE__;
export using uint16_t = uint16;
export using uint32 = __UINT32_TYPE__;
export using uint32_t = uint32;
export using uint64 = __UINT64_TYPE__;
export using uint64_t = uint64;

export using int8 = __INT8_TYPE__; // to make sure char is actually signed (as this is implementation defined)
export using int8_t = int8;
export using int16 = __UINT16_TYPE__;
export using int16_t = int16;
export using int32 = __UINT32_TYPE__;
export using int32_t = int32;
export using int64 = __UINT64_TYPE__;
export using int64_t = int64;

export using float32 = float;
export using float32_t = double;
export using float64 = double;
export using float64_t = float64;

// no non suffix version of this typedef, as this could cause issues with variable and method names.
export using size_t = __SIZE_TYPE__;
export using ptrdiff = __PTRDIFF_TYPE__;
export using ptrdiff_t = ptrdiff;
export using uintptr = __UINTPTR_TYPE__;
export using uintptr_t = uintptr;
export using intptr = __INTPTR_TYPE__;
export using intptr_t = intptr;
export using nullptr_t = decltype(nullptr);
export namespace ESTD
{

    using ::int8;
    using ::int8_t;
    using ::int16;
    using ::int16_t;
    using ::int32;
    using ::int32_t;
    using ::int64;
    using ::int64_t;
    using ::uint8;
    using ::uint8_t;
    using ::uint16;
    using ::uint16_t;
    using ::uint32;
    using ::uint32_t;
    using ::uint64;
    using ::uint64_t;
    using ::uint8;
    using ::uint8_t;
    using ::uint16;
    using ::uint16_t;
    using ::uint32;
    using ::uint32_t;
    using ::uint64;
    using ::uint64_t;

    using ::float32;
    using ::float64;

    using ::size_t;
    using ::ptrdiff;
    using ::ptrdiff_t;
    using ::uintptr;
    using ::uintptr_t;
    using ::intptr;
    using ::intptr_t;

}
