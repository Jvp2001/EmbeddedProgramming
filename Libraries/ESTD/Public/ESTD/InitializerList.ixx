//
// Created by mirror on 19/12/2026.
//

export module ESTD:InitializerList;
import :BaseTypes;

// Defined in std for meta.
namespace std
{
    export template<typename T>
    class initializer_list
    {
    public:
        using value_type = T;
        using reference = const T&;
        using const_reference = const T&;
        using size_type = ESTD::size_t;
        using iterator = const T*;
        using const_iterator = const T*;

        constexpr initializer_list() noexcept = default;

        constexpr auto size() const noexcept -> size_type
        {
            return Length;
        }
        constexpr auto begin() const noexcept -> const_iterator
        {
            return Array;
        }
        constexpr auto end() const noexcept -> const_iterator
        {
            return Array + Length;
        }

    private:
        // The compiler invokes this private constructor when lowering {...}
        constexpr initializer_list(const T* Array, size_type Length) noexcept : Array(Array), Length(Length)
        {
        }

        const T* Array{};
        size_type Length{};
    };

    export template<typename T>
    constexpr auto begin(initializer_list<T> List) noexcept -> const T*
    {
        return List.begin();
    }

    export template<typename T>
    constexpr auto end(initializer_list<T> List) noexcept -> const T*
    {
        return List.end();
    }
} // namespace std

namespace ESTD
{
    export template<typename T>
    using InitializerList = std::initializer_list<T>;
} // namespace ESTD
