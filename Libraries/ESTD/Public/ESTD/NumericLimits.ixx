//
// Created by mirror on 16/12/2026.
//

export module ESTD:NumericLimits;
import :BaseTypes;
import :Concepts;

namespace ESTD
{
    namespace Detail
    {
    }
}

export namespace ESTD
{
    enum FloatRoundStyle
    {
        RoundIndeterminate = -1,
        RoundTowardsZero = 0,
        RoundToNearest = 1,
        RoundTowardsInfinity = 2,
        RoundTowardsNegativeInfinity = 3,
    };

    template<typename T>
    struct NumericLimits
    {
        static constexpr bool IsSpecialised {};
        static constexpr T Min() noexcept { return T {}; }
        static constexpr T Max() noexcept { return T {}; }
        static constexpr T Lowest() noexcept { return T {}; }

        static constexpr int32 Digits {};
        static constexpr int32 Digits10 {};
        static constexpr int32 MaxDigits10 {};
        static constexpr bool IsSigned {};
        static constexpr bool IsInteger {};
        static constexpr bool IsExact {};
        static constexpr int32 Radix {};

        static constexpr T Epsilon() noexcept { return T {}; }

        static constexpr T RoundError() noexcept { return T {}; }

        static constexpr int32 MinExponent {};
        static constexpr int32 MinExponent10 {};
        static constexpr int32 MaxExponent {};
        static constexpr int32 MaxExponent10 {};

        static constexpr bool HasInfinity {};
        static constexpr bool HasQuietNaN {};
        static constexpr bool HasSignalingNaN {};

        static constexpr T Infinity() noexcept { return T {}; }
        static constexpr T QuietNaN() noexcept { return T {}; }
        static constexpr T SignalingNaN() noexcept { return T {}; }
        static constexpr T NegativeInfinity() noexcept { return T {}; }


        static constexpr bool IsIEC559 {};
        static constexpr bool IsBounded {};
        static constexpr bool IsModulo {};

        static constexpr bool Traps {};
        static constexpr bool TinynessBefore {};
        static constexpr FloatRoundStyle RoundStyle {RoundTowardsZero};
    };

    template<typename T>
    struct NumericLimits<const T> : NumericLimits<T>
    {
    };

    template<typename T>
    struct NumericLimits<volatile T> : NumericLimits<T>
    {
    };

    template<typename T>
    struct NumericLimits<const volatile T> : NumericLimits<T>
    {
    };

    // Integer base
    template<typename T, bool Signed = SignedIntegral<T>>
    struct IntLimits : NumericLimits<void>
    {
        static constexpr bool IsSpecialised {true};
        static constexpr bool IsSigned {Signed};
        static constexpr bool IsInteger {true};
        static constexpr bool IsExact {true};
        static constexpr bool IsBounded {true};
        static constexpr int32 Digits {static_cast<int32>(sizeof(T) * __CHAR_BIT__ - (Signed ? 1 : 0))};
        static constexpr int32 Digits10 {Digits * 30103 / 100000};

        static constexpr auto Min() noexcept -> T
        {
            if constexpr (Signed)
            {
                return static_cast<T>(static_cast<uint64>(1) << Digits);
            }
            return T {0};
        }

        static constexpr auto Max() noexcept -> T
        {
            if constexpr (Signed)
            {
                return static_cast<T>(compl Min());
            }
            return static_cast<T>(compl T {0});
        }

        static constexpr auto Lowest() noexcept -> T
        {
            return Min();
        }
    };

    // Boolean
    template<>
    struct NumericLimits<bool> : NumericLimits<void>
    {
        static constexpr bool IsSpecialised {true};
        static constexpr bool IsInteger {true};
        static constexpr bool IsExact {true};
        static constexpr bool IsBounded {true};
        static constexpr int32 Radix {2};
        static constexpr int32 Digits {1};

        static constexpr auto Min() noexcept -> bool
        {
            return false;
        }

        static constexpr auto Max() noexcept -> bool
        {
            return true;
        }

        static constexpr auto Lowest() noexcept -> bool
        {
            return false;
        }
    };

    // Standard Integer Specialisations
    template<> struct NumericLimits<char> : IntLimits<char> {};
    template<> struct NumericLimits<int16_t> : IntLimits<int16_t> {};
    template<> struct NumericLimits<int32> : IntLimits<int32> {};
    template<> struct NumericLimits<int64> : IntLimits<int64> {};
    template<> struct NumericLimits<uint8> : IntLimits<uint8> {};


    template<>
    struct NumericLimits<float> : NumericLimits<void>
    {
        static constexpr bool IsSpecialised {true};
        static constexpr bool IsSigned {true};
        static constexpr bool IsInteger {false};
        static constexpr bool IsIEC559 {true};
        static constexpr bool IsBounded {true};
        static constexpr int32_t Radix {__FLT_RADIX__};
        static constexpr int32_t Digits {__FLT_MANT_DIG__};
        static constexpr int32_t Digits10 {__FLT_DIG__};
        static constexpr int32_t MaxDigits10 {__FLT_DIG__};
        static constexpr int MinExponent {__FLT_MIN_EXP__};
        static constexpr int MinExponent10 {__FLT_MIN_10_EXP__};
        static constexpr int MaxExponent {__FLT_MAX_EXP__};
        static constexpr int MaxExponent10 {__FLT_MAX_10_EXP__};

        static constexpr bool HasInfinity {__FLT_HAS_INFINITY__};
        static constexpr bool HasQuietNaN {__FLT_HAS_QUIET_NAN__};
        static constexpr bool HasSignalingNaN {__FLT_HAS_QUIET_NAN__};
        static constexpr FloatRoundStyle RoundStyle {RoundToNearest};


        static constexpr auto Min() noexcept -> float { return __FLT_MIN__; }
        static constexpr auto Max() noexcept -> float { return __FLT_MAX__; }
        static constexpr auto Lowest() noexcept -> float { return -__FLT_MAX__; }
        static constexpr auto Epsilon() noexcept -> float { return __FLT_EPSILON__; }
        static constexpr auto RoundError() noexcept -> float { return 0.5f; }
        static constexpr auto Infinity() noexcept -> float { return __builtin_inff(); }
        static constexpr auto QuietNaN() noexcept -> float { return __builtin_nanf(""); }
        static constexpr auto SignalingNaN() noexcept -> float { return __builtin_nansf(""); }

    };

    template<>
    struct NumericLimits<double> : NumericLimits<void>
    {
        static constexpr bool IsSpecialised {true};
        static constexpr bool IsSigned {true};
        static constexpr bool IsInteger {false};
        static constexpr bool IsIEC559 {true};
        static constexpr bool IsBounded {true};
        static constexpr int32_t Radix {__FLT_RADIX__};
        static constexpr int32_t Digits {__DBL_MANT_DIG__};
        static constexpr int32_t Digits10 {__DBL_DIG__};
        static constexpr int32_t MaxDigits10 {__DBL_DIG__};
        static constexpr int MinExponent {__DBL_MIN_EXP__};
        static constexpr int MinExponent10 {__DBL_MIN_10_EXP__};
        static constexpr int MaxExponent {__DBL_MAX_EXP__};
        static constexpr int MaxExponent10 {__DBL_MAX_10_EXP__};

        static constexpr bool HasInfinity {__DBL_HAS_INFINITY__};
        static constexpr bool HasQuietNaN {__DBL_HAS_QUIET_NAN__};
        static constexpr bool HasSignalingNaN {__DBL_HAS_QUIET_NAN__};
        static constexpr FloatRoundStyle RoundStyle {RoundToNearest};


        static constexpr auto Min() noexcept -> float { return __DBL_MIN__; }
        static constexpr auto Max() noexcept -> float { return __DBL_MAX__; }
        static constexpr auto Lowest() noexcept -> float { return -__DBL_MAX__; }
        static constexpr auto Epsilon() noexcept -> float { return __DBL_EPSILON__; }
        static constexpr auto RoundError() noexcept -> double { return 0.5; }
        static constexpr auto Infinity() noexcept -> float { return __builtin_inff(); }
        static constexpr auto QuietNaN() noexcept -> float { return __builtin_nanf(""); }
        static constexpr auto SignalingNaN() noexcept -> float { return __builtin_nansf(""); }

    };


}
