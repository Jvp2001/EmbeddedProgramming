export module ESTD:String;
import :BaseTypes;
import :Concepts;
import :StringView;
import :FixedString;
export namespace ESTD
{

    // Owns up to Capacity characters. One type for every length, so it works as a
    // plain member, at compile time and as a template argument.
    template<size_t N = 31>
    struct String
    {
        static constexpr size_t Capacity = N;

        char Str[Capacity + 1]{};
        size_t Length{};

        constexpr String() noexcept = default;

        // Any literal or char array that fits. Too long is a compile error.
        template<size_t M>
            requires(M <= Capacity + 1)
        constexpr String(const char (&Text)[M]) noexcept
        {
            while (Length + 1 < M and Text[Length] not_eq '\0')
            {
                Str[Length] = Text[Length];
                ++Length;
            }
        }

        template<size_t M>
            requires(M <= Capacity)
        constexpr String(const FixedString<M>& Text) noexcept : String{Text.Str}
        {
        }

        // From a String with a smaller capacity.
        template<size_t M>
            requires(M < Capacity)
        constexpr String(const String<M>& Text) noexcept : Length{Text.Length}
        {
            for (size_t I = 0; I < Length; ++I)
                Str[I] = Text.Str[I];
        }

        [[nodiscard]] constexpr auto data() const noexcept -> const char*
        {
            return Str;
        }
        [[nodiscard]] constexpr auto size() const noexcept -> size_t
        {
            return Length;
        }
        constexpr operator const char*() const noexcept
        {
            return Str;
        }
    };

    // Without an explicit size, the capacity fits the initializer exactly.
    template<size_t M>
    String(const char (&)[M]) -> String<M - 1>;

    template<size_t M>
    String(const FixedString<M>&) -> String<M>;

    template<typename T, size_t L = 32>
        requires requires(const T& Value, void (*Take)(StringView)) { Take(Value); }
    constexpr auto operator==(const String<L>& Lhs, const T& Rhs) noexcept -> bool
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
    consteval auto operator"" fs()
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
} // namespace ESTD
