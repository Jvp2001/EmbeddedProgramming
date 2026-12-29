//
// Created by mirror on 25/12/2026.
//

export module ESTD:FixedString;
import :BaseTypes;
export namespace ESTD
{
    // Exact-size string. Used by _cs, concatenation and long template arguments.
    template<size_t N>
    struct FixedString
    {
        char Str[N + 1]{}; // Includes the null terminator.

        constexpr FixedString() noexcept = default;
        constexpr FixedString(const char (&Text)[N + 1]) noexcept
        {
            for (size_t I = 0; I < N; ++I)
                Str[I] = Text[I];
        }

        [[nodiscard]] constexpr auto data() const noexcept -> const char*
        {
            return Str;
        }
        [[nodiscard]] constexpr auto size() const noexcept -> size_t
        {
            return N;
        }
        // Allows: const char* Ptr = MyString; also provides MyString[I].
        constexpr operator const char*() const noexcept
        {
            return Str;
        }
    };

    template<size_t N>
    FixedString(const char (&)[N]) -> FixedString<N - 1>;
} // namespace ESTD
