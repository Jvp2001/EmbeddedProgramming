export module ESTD:String;
import :BaseTypes;
import :Concepts;
import :StringView;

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

        [[nodiscard]] constexpr auto data() const noexcept -> const char* { return Str; }
        [[nodiscard]] constexpr auto size() const noexcept -> size_t { return N; }
        // Allows: const char* Ptr = MyString; also provides MyString[I].
        constexpr operator const char*() const noexcept { return Str; }
    };

    template<size_t N>
    FixedString(const char (&)[N]) -> FixedString<N - 1>;

    // Owns up to Capacity characters. One type for every length, so it works as a
    // plain member, at compile time and as a template argument.
    struct String
    {
        static constexpr size_t Capacity = 31;

        char Str[Capacity + 1]{};
        size_t Length{};

        constexpr String() noexcept = default;

        template<size_t N>
        constexpr String(const char (&Text)[N]) noexcept : Length{N - 1}
        {
            // static_assert(N - 1 <= Capacity, "Text is too long for String");
            for (size_t I = 0; I < Length; ++I)
                Str[I] = Text[I];
        }

        template<size_t N>
        constexpr String(const FixedString<N>& Text) noexcept : String{Text.Str} {}

        [[nodiscard]] constexpr auto data() const noexcept -> const char* { return Str; }
        [[nodiscard]] constexpr auto size() const noexcept -> size_t { return Length; }
        constexpr operator const char*() const noexcept { return Str; }
    };

    template<typename T>
        requires requires(const T& Value, void (*Take)(StringView)) { Take(Value); }
    constexpr auto operator==(const String& Lhs, const T& Rhs) noexcept -> bool
    {
        return StringView{Lhs} == StringView{Rhs};
    }

    template<size_t A, size_t B>
    constexpr auto operator+(const FixedString<A>& Lhs, const FixedString<B>& Rhs) noexcept -> FixedString<A + B>
    {
        FixedString<A + B> Result;
        for (size_t I = 0; I < A; ++I)
            Result.Str[I] = Lhs.Str[I];
        for (size_t I = 0; I < B; ++I)
            Result.Str[A + I] = Rhs.Str[I];
        return Result;
    }

    // Compare contents, not pointers.
    template<size_t A, size_t B>
    constexpr auto operator==(const FixedString<A>& Lhs, const FixedString<B>& Rhs) noexcept -> bool
    {
        return StringView{Lhs} == StringView{Rhs};
    }

    // Exact match for literals, char arrays, const char* and StringView.
    template<size_t N, typename T>
        requires requires(const T& Value, void (*Take)(StringView)) { Take(Value); }
    constexpr auto operator==(const FixedString<N>& Lhs, const T& Rhs) noexcept -> bool
    {
        return StringView{Lhs} == StringView{Rhs};
    }

    template<FixedString Text>
    consteval auto operator""_cs()
    {
        return Text;
    }

    template<typename T>
    concept Character = AnyOf<T, char, int8, uint8>;

    template<Character T>
    constexpr auto IsDigit(T Char) noexcept -> bool
    {
        return Char >= '0' and Char <= '9';
    }
}
