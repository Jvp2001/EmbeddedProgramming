//
// Created by mirror on 21/12/2026.
//

#pragma once

#if defined(__GNUC__) // GCC and Clang (including clang-cl)
#if not defined(__clang__)
#define SPECIFICALLY_GCC
#endif
#else
#define GCC_OR_CLANG
#endif

#ifdef SPECIFICALLY_GCC
#define NAKED [[gnu::naked]]
#define SECTION(Name) [[gnu::section(Name)]]
#define USED [[gnu::used]]
#define USED_SECTION(Name) [[gnu::used, gnu::section(Name)]]
#define RETAINED_USED_SECTION(Name) [[gnu::used, gnu::retain, gnu::section(Name)]]
#define NORETURN [[noreturn]]
#define WEAK [[gnu::weak]]
#else
#error "Unsupported compiler!"
#endif


#if not defined(_MSVC_VER) and not defined(__clang__)
#define asm __asm__
#endif
#if defined(_MSVC_VER) and not defined(__clang__)
#define FORCEINLINE __forceinline
#elif defined(__GNUC__) // GCC and Clang (including clang-cl)
#if defined(__cplusplus)
#define FORCEINLINE [[gnu::always_inline]] inline
#else
#define FORCEINLINE __attribute__((always_inline))
#endif
#else
#define FORCEINLINE __forceinline
#endif

#if defined(__GNUC__) and not defined(__clang__) and __GNUC__ >= 16

#define ESTD_CAT_(A, B) A##B
#define ESTD_CAT(A, B) ESTD_CAT_(A, B)
#define ESTD_UNIQUE(Name) ESTD_CAT(Name, __COUNTER__)

#define __ESTD_TRY_IMPL(Res, Expr) \
__extension__({ \
    auto Res = (Expr); \
    if (not Res.HasValue()) \
    {\
        Res.Trace(ESTD::Compiler::GetReturnAddress()); \
        return ESTD::Unexpected{ESTD::Move(Res).Error()}; \
    } \
    ESTD::Move(Res).Value();  /* T, or void for Result<void> */ \
})
#define ESTD_TRY(Expr) __ESTD_TRY_IMPL(ESTD_UNIQUE(ESTDTryResult__), Expr)

#else
#error "GCC 16 or later is required"
#endif
