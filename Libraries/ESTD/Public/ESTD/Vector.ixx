//
// Created by mirror on 19/12/2026.
//

export module ESTD:Vector;
import :BaseTypes;
import :InplaceVector;
import :InitializerList;

namespace ESTD
{
    export template<typename T, size_t Capacity = 128>
    class Vector : public InplaceVector<T, Capacity>
    {
        using Base = InplaceVector<T, Capacity>;

    public:
        using Base::Base;

        constexpr Vector(InitializerList<T> Init) noexcept
        {
            for (const auto& Item: Init)
            {
                this->EmplaceBack(Item);
            }
        }

        // Standard snake_case aliases for std meta
        template<typename... Arguments>
        constexpr auto emplace_back(Arguments&&... Args) noexcept -> T&
        {
            return this->EmplaceBack(Forward<Arguments>(Args)...);
        }


        constexpr auto push_back(const T& Value) noexcept -> void
        {
            this->EmplaceBack(Value);
        }

        constexpr auto push_back(T&& Value) noexcept -> void
        {
            this->EmplaceBack(Move(Value));
        }

        constexpr auto pop_back() noexcept -> void
        {
            this->PopBack();
        }

        constexpr auto clear() noexcept -> void
        {
            this->Clear();
        }
    };
} // namespace ESTD
