//
// Created by mirror on 19/12/2026.
//

export module ESTD:InitializerList;
import :BaseTypes;
namespace ESTD
{
    export template<typename T>
    class InitializerList
    {
    public:
        constexpr InitializerList(T Array, size_t Length) noexcept
            : Array(Array), Length(Length)
        {

        }

        constexpr auto Size() const noexcept -> size_t { return size(); }
        constexpr auto Begin() const noexcept -> const T* { return begin(); }
        constexpr auto End() const noexcept -> const T*{ return Array + Length; }

        // std naming conventions
        constexpr auto size() const noexcept -> size_t { return Length; }
        constexpr auto begin() const noexcept -> const T* { return Array; }
        constexpr auto end() const noexcept -> const T* { return Array + Length; }

    private:
        const T* Array{};
        size_t Length{};

    };
}
