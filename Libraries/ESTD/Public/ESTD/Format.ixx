export module ESTD:Format;
import :BaseTypes;
import :Concepts;
import :String;
import :StringView;
import :Compiler;
import :Meta;
import :Utility;

/*
    auto Text = ESTD::Format<64>("Value: {}", 42);   // returns owned text
    ESTD::FormatTo(Buffer, "Value: {}", 42);         // overwrites a char array

    ESTD::FormatBuffer Sink{Buffer};                 // appends across calls
    ESTD::FormatTo(Sink, "a={} ", 1);
    ESTD::FormatTo(Sink, "b={}", 2);

    Specs (integers): {:d} {:x} {:X} {:b} {:#x} {:08X}
    Custom types: specialise ESTD::Formatter<MyType>.
*/
namespace ESTD
{
    // Appends into caller-owned memory, truncating safely and staying null-terminated.
    export class FormatBuffer
    {
    public:
        constexpr FormatBuffer(char* Data, size_t Capacity) noexcept : Chars{Data}, Capacity{Capacity}
        {
            Terminate();
        }

        template<size_t N>
        constexpr FormatBuffer(char (&Data)[N]) noexcept : FormatBuffer{Data, N}
        {
        }

        constexpr auto Append(char Char) noexcept -> void
        {
            if (Length + 1 < Capacity)
            {
                Chars[Length++] = Char;
                Terminate();
            }
            else
            {
                bTruncated = true;
            }
        }

        constexpr auto Append(StringView Text) noexcept -> void
        {
            for (char Char: Text)
                Append(Char);
        }

        constexpr auto Append(char Char, size_t Count) noexcept -> void
        {
            while (Count-- > 0)
                Append(Char);
        }

        [[nodiscard]] constexpr auto data() const noexcept -> const char*
        {
            return Chars;
        }
        [[nodiscard]] constexpr auto size() const noexcept -> size_t
        {
            return Length;
        }
        [[nodiscard]] constexpr auto Truncated() const noexcept -> bool
        {
            return bTruncated;
        }
        constexpr operator StringView() const noexcept
        {
            return {Chars, Length};
        }

    private:
        constexpr auto Terminate() noexcept -> void
        {
            if (Capacity > 0)
                Chars[Length] = '\0';
        }

        char* Chars{};
        size_t Capacity{};
        size_t Length{};
        bool bTruncated{false};
    };

    // Owned result of Format<N>(). N includes the null terminator.
    export template<size_t N>
    struct FixedText
    {
        char Chars[N]{};
        size_t Length{};
        bool bTruncated{false};

        [[nodiscard]] constexpr auto data() const noexcept -> const char*
        {
            return Chars;
        }
        [[nodiscard]] constexpr auto size() const noexcept -> size_t
        {
            return Length;
        }
        [[nodiscard]] constexpr auto Truncated() const noexcept -> bool
        {
            return bTruncated;
        }
        constexpr operator StringView() const noexcept
        {
            return {Chars, Length};
        }
    };

    export struct FormatSpec
    {
        uint8 Base{10};
        uint8 Width{0};
        char Fill{' '};
        bool bUppercase{false};
        bool bPrefix{false};
    };

    export template<typename T>
    struct Formatter;

    template<typename T>
    concept Text = requires(const T& Value, void (*Take)(StringView)) { Take(Value); };

    template<typename T>
    concept Integer = SameAs<T, signed char> or SameAs<T, unsigned char> or SameAs<T, short> or
                      SameAs<T, unsigned short> or SameAs<T, int> or SameAs<T, unsigned int> or SameAs<T, long> or
                      SameAs<T, unsigned long> or SameAs<T, long long> or SameAs<T, unsigned long long>;

    template<typename T>
    concept Formattable = requires(FormatBuffer& Out, const T& Value, FormatSpec Spec)
    { Formatter<RemoveCVRef_T<T>>::Format(Out, Value, Spec); };

    namespace Detail
    {
        constexpr auto ParseSpec(StringView Str, size_t& Pos) noexcept -> FormatSpec
        {
            FormatSpec Spec{};
            const auto Take = [&](char Char)
            {
                const bool bMatch = Pos < Str.size() and Str[Pos] == Char;
                Pos += bMatch;
                return bMatch;
            };

            Spec.bPrefix = Take('#');
            if (Take('0'))
                Spec.Fill = '0';
            while (Pos < Str.size() and IsDigit(Str[Pos]))
                Spec.Width = static_cast<uint8>(Spec.Width * 10 + (Str[Pos++] - '0'));

            if (Take('x'))
                Spec.Base = 16;
            else if (Take('X'))
            {
                Spec.Base = 16;
                Spec.bUppercase = true;
            }
            else if (Take('b'))
                Spec.Base = 2;
            else
                Take('d');

            return Spec;
        }
    } // namespace Detail

    // Checked at compile time: brace matching and argument count.
    template<typename... Arguments>
    struct BasicFormatString
    {
        StringView Str;

        template<Text T>
        consteval BasicFormatString(const T& Source) noexcept : Str{Source}
        {
            size_t Count = 0;
            for (size_t I = 0; I < Str.size(); ++I)
            {
                const char Char = Str[I];
                if (Char != '{' and Char != '}')
                    continue;
                if (I + 1 < Str.size() and Str[I + 1] == Char) // "{{" or "}}"
                {
                    ++I;
                    continue;
                }
                if (Char == '}')
                    Compiler::HaltCompilation<"Unmatched '}'!">();

                ++I;
                if (I < Str.size() and Str[I] == ':')
                {
                    ++I;
                    static_cast<void>(Detail::ParseSpec(Str, I));
                }
                if (I >= Str.size() or Str[I] != '}')
                    Compiler::HaltCompilation<"Malformed format string; missing '}'!">();
                ++Count;
            }

            if (Count != sizeof...(Arguments))
                Compiler::HaltCompilation<"Argument count does not match the number of placeholders!">();
        }
    };

    template<typename... Arguments>
    using FormatString = BasicFormatString<RemoveCVRef_T<Arguments>...>;

    // Appends to an existing sink. Returns the total size of its contents.
    export template<Formattable... Arguments>
    constexpr auto FormatTo(FormatBuffer& Out, FormatString<Arguments...> Format, const Arguments&... Args) noexcept
            -> size_t
    {
        const StringView Str = Format.Str;
        size_t Next = 0;

        for (size_t I = 0; I < Str.size(); ++I)
        {
            const char Char = Str[I];
            if (Char != '{' and Char != '}')
            {
                Out.Append(Char);
                continue;
            }
            if (Str[I + 1] == Char) // Escaped brace; the constructor guarantees I + 1 exists.
            {
                Out.Append(Char);
                ++I;
                continue;
            }

            ++I; // Skip '{'
            FormatSpec Spec{};
            if (Str[I] == ':')
            {
                ++I;
                Spec = Detail::ParseSpec(Str, I);
            }

            size_t Current = 0;
            ((Current++ == Next ? Formatter<RemoveCVRef_T<Arguments>>::Format(Out, Args, Spec) : void()), ...);
            ++Next;
        }
        return Out.size();
    }

    // Overwrites a char array. Returns the number of characters written.
    export template<size_t N, Formattable... Arguments>
    constexpr auto FormatTo(char (&Buffer)[N], FormatString<Arguments...> Format, const Arguments&... Args) noexcept
            -> size_t
    {
        FormatBuffer Out{Buffer};
        return FormatTo(Out, Format, Args...);
    }

    // Returns the formatted text by value.
    export template<size_t N, Formattable... Arguments>
    [[nodiscard]] constexpr auto Format(FormatString<Arguments...> Format, const Arguments&... Args) noexcept
            -> FixedText<N>
    {
        FixedText<N> Result;
        FormatBuffer Out{Result.Chars};
        FormatTo(Out, Format, Args...);
        Result.Length = Out.size();
        Result.bTruncated = Out.Truncated();
        return Result;
    }

    template<Text T>
    struct Formatter<T>
    {
        static constexpr auto Format(FormatBuffer& Out, const T& Value, FormatSpec) noexcept -> void
        {
            Out.Append(StringView{Value});
        }
    };

    template<>
    struct Formatter<bool>
    {
        static constexpr auto Format(FormatBuffer& Out, bool Value, FormatSpec) noexcept -> void
        {
            Out.Append(StringView{Value ? "true" : "false"});
        }
    };

    template<>
    struct Formatter<char>
    {
        static constexpr auto Format(FormatBuffer& Out, char Value, FormatSpec) noexcept -> void
        {
            Out.Append(Value);
        }
    };

    template<Integer T>
    struct Formatter<T>
    {
        static constexpr auto Format(FormatBuffer& Out, T Value, FormatSpec Spec) noexcept -> void
        {
            using UnsignedT = Conditional_T<sizeof(T) <= 4, uint32, uint64>;
            UnsignedT Magnitude = static_cast<UnsignedT>(Value);
            bool bNegative = false;

            if constexpr (static_cast<T>(-1) < static_cast<T>(0))
            {
                if (Value < 0 and Spec.Base == 10)
                {
                    bNegative = true;
                    Magnitude = UnsignedT{0} - Magnitude;
                }
            }

            char Digits[64]{};
            size_t Count = 0;
            const char* Table = Spec.bUppercase ? "0123456789ABCDEF" : "0123456789abcdef";
            do
            {
                Digits[Count++] = Table[Magnitude % Spec.Base];
                Magnitude /= Spec.Base;
            } while (Magnitude > 0);

            const bool bPrefix = Spec.bPrefix and Spec.Base != 10;
            const size_t Total = Count + (bNegative ? 1 : 0) + (bPrefix ? 2 : 0);
            const size_t Padding = Spec.Width > Total ? Spec.Width - Total : 0;

            if (Spec.Fill == ' ')
                Out.Append(' ', Padding);
            if (bNegative)
                Out.Append('-');
            if (bPrefix)
            {
                Out.Append('0');
                Out.Append(Spec.Base == 2 ? 'b' : Spec.bUppercase ? 'X' : 'x');
            }
            if (Spec.Fill == '0')
                Out.Append('0', Padding);
            while (Count > 0)
                Out.Append(Digits[--Count]);
        }
    };

    // Non-text pointers print as a full-width address.
    template<typename T>
        requires(not Text<T*>)
    struct Formatter<T*>
    {
        static auto Format(FormatBuffer& Out, const T* Value, FormatSpec) noexcept -> void
        {
            const FormatSpec Address{.Base = 16, .Width = sizeof(uintptr_t) * 2 + 2, .Fill = '0', .bPrefix = true};
            Formatter<uintptr_t>::Format(Out, reinterpret_cast<uintptr_t>(Value), Address);
        }
    };

    // TODO: reflection-based struct printing. Prints nothing yet, as before.
    template<typename T>
        requires(__is_class(T) and not Text<T>)
    struct Formatter<T>
    {
        static constexpr auto Format(FormatBuffer&, const T&, FormatSpec) noexcept -> void
        {
            template for (Meta::Info Member: Meta::MembersOf<T>())
            {
                Meta::NameOf(Member);
            }
        }
    };
    struct FormatterIgnore
    {
    };

    struct FormatterOptions
    {
        bool bNewLine{false};
        bool bUseMemberNameAsLabels{true};
        String MemberNameSeparator{": "_cs};
        String Separator{", "};
    };


    export template<typename T>
        requires(Meta::IsClassType<T>() and not Text<T>)
    constexpr void FormatTo(FormatBuffer& OutBuffer, const T& Value, FormatSpec Spec)
    {
        FormatterOptions Options = Meta::HasAnnotation<FormatterOptions>(^^T)
                                           ? Meta::GetAnnotation<FormatterOptions, T>()
                                           : FormatterOptions{};

        constexpr size_t Count = Meta::MembersOf<T>().size();

        if constexpr (Count > 0)
        {
            template for (constexpr size_t Index: MakeIndexSequence<Count>::Values)
            {
                OutBuffer.Append(Meta::NameOf(Meta::MembersOf<T>()[Index]));
                OutBuffer.Append(": ");
                const auto& MemberValue = Value.[:Meta::MembersOf<T>()[Index]:];
                using MemberType = RemoveCVRef_T<decltype(MemberValue)>;
                Formatter<MemberType>::Format(OutBuffer, Value.[:Meta::MembersOf<T>()[Index]:], FormatSpec{});

                if constexpr (Index + 1 < Count)
                {
                    OutBuffer.Append(", ");
                }
            }
            // template for (constexpr Meta::Info Member: Meta::MembersOf<T>())
            // {
            //     if (Options.bUseMemberNameAsLabels)
            //     {
            //         auto MemberName = Meta::NameOf(Member);
            //         OutBuffer.Append(MemberName);
            //         OutBuffer.Append(Options.MemberNameSeparator);
            //     }
            //
            //     OutBuffer.Append(Value.[:Member:]);
            //     OutBuffer.Append(Options.Separator);
            //
            //     if (Options.bNewLine)
            //     {
            //         OutBuffer.Append('\n');
            //     }
            // }
        }
    }
} // namespace ESTD
