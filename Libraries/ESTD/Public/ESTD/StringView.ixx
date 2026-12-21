//
// Created by mirror on 19/12/2026.
//

export module ESTD:StringView;
import :BaseTypes;
namespace ESTD
{
    export template<typename C>
    struct BasicStringView
    {
        const C* Ptr;
        size_t Length;

        constexpr auto Data() const noexcept -> const C* { return data(); }
        constexpr auto Size() const noexcept -> size_t { return size(); }

        constexpr auto data() const noexcept -> const C* { return Ptr; }
        constexpr auto size() const noexcept -> size_t { return Length; }



    };
    export struct StringView : BasicStringView<char>
    {
        using BasicStringView::BasicStringView;

    };

}

