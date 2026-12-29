//
// Created by mirror on 21/12/2026.
//

export module ESTD:Array;
import :BaseTypes;
import :Move;

export namespace ESTD
{
    template<typename T, size_t N>
    struct Array
    {
        // Public aggregate storage (keeps sizeof(Array<T, N>) == sizeof(T) * N a
        T Elems[N];


        explicit constexpr  Array() noexcept
        {
            Fill(T{});
        }
        explicit constexpr Array(T DefaultValue) noexcept
        {
            Fill(DefaultValue);
        }
        const auto begin() noexcept -> T*
        {
            return Elems;
        }
        const auto begin() const noexcept -> const T*
        {
            return Elems;
        }
        const auto cbegin() const noexcept -> const T*
        {
            return Elems;
        }

        const auto end() noexcept -> T*
        {
            return Elems + N;
        }
        const auto end() const noexcept -> const T*
        {
            return Elems + N;
        }
        const auto cend() const noexcept -> const T*
        {
            return Elems + N;
        }

        template<typename TSelf>
        constexpr auto&& operator[](this TSelf&& Self, size_t Index)
        {
            return ForwardLike<TSelf>(Self.Elems[Index]);
        }

        template<typename TSelf>
        constexpr auto&& Front(this TSelf&& Self)
        {
            return ForwardLike<TSelf>(Self.Elems[0]);
        }

        template<typename TSelf>
        constexpr auto&& Back(this TSelf&& Self)
        {
            return ForwardLike<TSelf>(Self.Elems[N - 1]);
        }

        static constexpr auto size() noexcept -> size_t
        {
            return N;
        }
        static constexpr auto Size() noexcept -> size_t
        {
            return N;
        }
        static constexpr auto MaxSize() noexcept -> size_t
        {
            return N;
        }
        static constexpr auto empty() noexcept -> bool
        {
            return false;
        }
        static constexpr auto Empty() noexcept -> bool
        {
            return false;
        }

        constexpr auto Fill(const T& Value) noexcept -> void
        {
            for (size_t I = 0uz; I < N; ++I)
            {
                Elems[I] = Value;
            }
        }

        friend constexpr auto operator==(const Array& A, const Array& B) noexcept -> bool
        {
            for (size_t I = 0uz; I < N; ++I)
            {
                if (A.Elems[I] not_eq B.Elems[I])
                {
                    return false;
                }
            }
            return true;
        }

        friend constexpr auto operator<=>(const Array& A, const Array& B) noexcept -> bool
        {
            for (size_t I = 0uz; I < N; ++I)
            {
                if (auto Cmp = A.Elems[I] <=> B.Elems[I]; Cmp not_eq 0)
                {
                    return Cmp;
                }
            }

            return A.Elems[0] <=> B.Elems[0];
        }


    };

    // CTAD Guide: Array{1,2,3} == Array<int, 3>
    template<typename First, typename... Rest>
        requires AllTheSame<First, Rest...>
    Array(First, Rest...) -> Array<First, 1 + sizeof...(Rest)>;

    template<typename T, size_t N>
        requires(not ArrayType<T> and CopyConstructible<RemoveCV_T<T>>)
    constexpr auto ToArray(T (&Arr)[N]) -> Array<RemoveCV_T<T>, N>
    {
        Array<RemoveCV_T<T>, N> Result{};
        for (size_t I = 0uz; I < N; ++I)
        {
            Result.Elems[I] = Arr[I];
        }

        return Result;
    }

    template<typename T, size_t N>
        requires(not ArrayType<T> and MoveConstructible<RemoveCV_T<T>>)
    constexpr auto ToArray(T (&Arr)[N]) -> Array<RemoveCV_T<T>, N>
    {
        Array<RemoveCV_T<T>, N> Result{};
        for (size_t I = 0uz; I < N; ++I)
        {
            Result.Elems[I] = Move(Arr[I]);
        }

        return Result;
    }
} // namespace ESTD


namespace ESTD
{
    template<typename T>
    struct Array<T, 0>
    {
        constexpr auto begin() noexcept -> T*
        {
            return nullptr;
        }
        constexpr auto begin() const noexcept -> const T*
        {
            return nullptr;
        }
        constexpr auto end() noexcept -> T*
        {
            return nullptr;
        }
        constexpr auto end() const noexcept -> const T*
        {
            return nullptr;
        }
        constexpr auto cbegin() noexcept -> const T*
        {
            return nullptr;
        }
        constexpr auto cbegin() const noexcept -> const T*
        {
            return nullptr;
        }
        constexpr auto size() noexcept -> size_t
        {
            return 0;
        }
        constexpr auto size() const noexcept -> size_t
        {
            return 0;
        }
        constexpr auto empty() noexcept -> bool
        {
            return false;
        }
        constexpr auto Empty() noexcept -> bool
        {
            return false;
        }

        constexpr auto Fill(const T& Value) noexcept -> void
        {
        }

        friend constexpr auto operator==(const Array& A, const Array& B) noexcept -> bool
        {
            return true;
        }
    };
} // namespace ESTD
