//
// Created by mirror on 16/12/2026.
//
module;


export module ESTD:String;
import :BaseTypes;
import :Concepts;


export namespace ESTD
{
    template <typename C, size_t N>
    struct BasicString
    {
        using CharType = C;
        static constexpr size_t SizeValue = N;
        constexpr BasicString(const C (&Arr)[N])
        {
            for (size_t I = 0; I < N; I++)
            {
                Str[I] = Arr[I];
            }
        }

        constexpr auto operator[](size_t I) const -> C
        {
            return Str[I];
        }

        auto operator[](size_t I, C Char) const -> decltype(*this)
        {
            Str[I] = Char;
            return *this;
        }
        constexpr auto Size() const -> size_t
        {
            return N - 1;
        }

        template <size_t NewStrSize>
        auto Set(SameAs<size_t> auto Start, SameAs<size_t> auto End, SameAs<BasicString<C, NewStrSize>> auto NewStr)  requires requires {End < Size() and End - Start == NewStrSize; }
        {
            for (size_t I = Start; I < End; ++I)
            {
                Str[I] = NewStr[I];
            }

            return *this;
        }

        constexpr bool operator==(const BasicString& Rhs) const {

            if (Size() != Rhs.Size()) return false;
            for (size_t I = 0; I < Size(); ++I)
                if (Str[I] != Rhs[I]) return false;
            return true;
        }

        constexpr bool operator!=(const BasicString& Rhs) const
        {
            return !(*this == Rhs);
        }

    private:
        C Str[N + 1] {}; // Includes null-terminator.



    };
    template<size_t N>
    struct String : BasicString<char, N>
    {

        using BasicString<char, N>::BasicString;

    };

    template<typename C, C... Chars>
    constexpr auto operator ""_cs()
    {
        return BasicString<C, sizeof...(Chars) + 1>({Chars..., C{}});
    }

    template <typename  C, size_t N1, size_t N2>
    constexpr auto operator +(ConvertibleTo<BasicString<C, N1>> auto Lhs, ConvertibleTo<BasicString<C, N2>> auto Rhs) -> String<decltype(Lhs)::Size + decltype(Rhs)::Size>
    {
        String<Lhs.Size() + Rhs.Size()> Result;
        Result.Set(0, Lhs.Size(), Lhs);
        Result.Set(Lhs.Size()+1, Rhs.Size(), Rhs);
        return Result;
    }

    template < auto S1,  auto S2>
    constexpr auto Join = S1.Set(S1.Size(), S2.Size(),  S2);

    static_assert("42"_cs == "42"_cs);


}
