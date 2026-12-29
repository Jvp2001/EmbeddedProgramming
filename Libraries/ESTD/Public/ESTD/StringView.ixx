export module ESTD:StringView;
import :BaseTypes;
import :Concepts;
import :FixedString;

export namespace ESTD
{
    // Non-owning view of text. Builds from a literal, char array or C string.
    // The source must stay alive while the view is used.
    class StringView
    {
    public:
        constexpr StringView() noexcept = default;
        constexpr StringView(const char* Data, size_t Size) noexcept : Ptr{Data}, Length{Size}
        {
        }

        template<typename T>
            requires requires(const T& Value)
            { requires SameAs<decltype(+Value), const char*> or SameAs<decltype(+Value), char*>; }
        constexpr StringView(const T& Text) noexcept : Ptr{Text}
        {
            // Arrays stop at the first '\0' or at their end, whichever comes first.
            size_t Limit = static_cast<size_t>(-1);
            if constexpr (not SameAs<T, const char*> and not SameAs<T, char*>)
                Limit = sizeof(T);

            while (Ptr and Length < Limit and Ptr[Length] != '\0')
                ++Length;
        }

        [[nodiscard]] constexpr auto data() const noexcept -> const char*
        {
            return Ptr;
        }
        [[nodiscard]] constexpr auto size() const noexcept -> size_t
        {
            return Length;
        }
        [[nodiscard]] constexpr auto empty() const noexcept -> bool
        {
            return Length == 0;
        }
        [[nodiscard]] constexpr auto begin() const noexcept -> const char*
        {
            return Ptr;
        }
        [[nodiscard]] constexpr auto end() const noexcept -> const char*
        {
            return Ptr + Length;
        }
        constexpr auto operator[](size_t Index) const noexcept -> char
        {
            return Ptr[Index];
        }

        friend constexpr auto operator==(const StringView Lhs, const StringView Rhs) noexcept -> bool
        {
            if (Lhs.size() != Rhs.size())
                return false;
            for (size_t I = 0; I < Lhs.size(); ++I)
                if (Lhs[I] != Rhs[I])
                    return false;
            return true;
        }

    private:
        const char* Ptr{};
        size_t Length{};
    };

    template<FixedString Str>
    constexpr auto operator""sv() -> StringView
    {
        return StringView{Str.data(), Str.size()};
    }
} // namespace ESTD
