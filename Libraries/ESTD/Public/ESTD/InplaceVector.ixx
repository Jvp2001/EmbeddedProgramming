//
// Created by mirror on 19/12/2026.
//
module;
#include "PlacementNew.h"
export module ESTD:InplaceVector;
import :BaseTypes;
import :Concepts;
import :Move;
import : Compiler;
namespace ESTD
{
    export template<typename T, size_t Capacity>
    class InplaceVector
    {
    public:
        using value_type = T;
        using size_type = size_t;
        using difference_type = ptrdiff_t;
        using reference = T&;
        using const_reference = const T&;
        using pointer = T*;
        using const_pointer = const T*;

    private:
        // Union avoids default-constructing unused elements in constexpr and runtime.
        union Slot
        {
            char Uninit;
            T Value;

            constexpr Slot() noexcept : Uninit{}
            {
            }
            constexpr ~Slot() noexcept
            {
            }
        };

        // Consteval-safe iterator: advances Slot* (array of Slot) instead of T* across union boundaries
        template<bool IsConst>
        struct SlotIterator
        {
            using SlotPtr = Conditional_T<IsConst, const Slot*, Slot*>;
            using ElemRef = Conditional_T<IsConst, const T&, T&>;
            using ElemPtr = Conditional_T<IsConst, const T*, T*>;

            SlotPtr Current{};

            constexpr auto operator*() const noexcept -> ElemRef
            {
                return Current->Value;
            }
            constexpr auto operator->() const noexcept -> ElemPtr
            {
                return &Current->Value;
            }

            constexpr auto operator++() noexcept -> SlotIterator&
            {
                ++Current;
                return *this;
            }

            constexpr auto operator++(int) noexcept -> SlotIterator
            {
                auto Tmp = *this;
                ++Current;
                return Tmp;
            }

            constexpr auto operator==(const SlotIterator&) const noexcept -> bool = default;
        };

        Slot Slots[Capacity]{};
        size_t FixedSize{};

        constexpr auto PtrAt(this auto&& Self, size_t Index) noexcept
        {
            return &Self.Slots[Index].Value;
        }

    public:
        using iterator = SlotIterator<false>;
        using const_iterator = SlotIterator<true>;

        constexpr InplaceVector() noexcept = default;

        constexpr InplaceVector(const InplaceVector& Other) noexcept
        {
            for (size_t Index{0uz}; Index < Other.FixedSize; ++Index)
            {
                new (PtrAt(Index)) T(Other.Slots[Index].Value);
            }
            FixedSize = Other.FixedSize;
        }

        constexpr InplaceVector(InplaceVector&& Other) noexcept
        {
            for (size_t Index{0uz}; Index < Other.FixedSize; ++Index)
            {
                new (PtrAt(Index)) T(Move(Other.Slots[Index].Value));
            }
            FixedSize = Other.FixedSize;
            Other.Clear();
        }

        constexpr ~InplaceVector() noexcept
            requires(TriviallyDestructible<T>)
        = default;

        constexpr ~InplaceVector() noexcept
        {
            Clear();
        }

        template<typename... Arguments>
        constexpr auto TryEmplaceBack(Arguments&&... Args) noexcept -> T*
        {
            if (FixedSize >= Capacity)
            {
                return nullptr;
            }

            T* Elem = new (PtrAt(FixedSize)) T(Forward<Arguments>(Args)...);
            ++FixedSize;
            return Elem;
        }

        constexpr auto TryPushBack(const T& Value) noexcept -> bool
        {
            return TryEmplaceBack(Value) not_eq nullptr;
        }

        constexpr auto TryPushBack(T&& Value) noexcept -> bool
        {
            return TryEmplaceBack(Move<T>(Value)) not_eq nullptr;
        }

        // Unchecked/consteval-checked insertion (compile error if Capacity exceeded in consteval)
        template<typename... Arguments>
        constexpr auto EmplaceBack(Arguments&&... Args) noexcept -> T&
        {

            {
                if (FixedSize >= Capacity)
                {}  //Compiler::HaltCompilation<"Cannot store this many items!">();
            }
            // Discard placement new at compile time when T* cannot convert to void* (e.g., std::meta::info)
            if constexpr (SameAs<T, decltype(^^int)>)
            {
                Slots[FixedSize].Value = T(Forward<Arguments>(Args)...);
                ++FixedSize;
                return Slots[FixedSize - 1].Value;
            }
            else
            {
                T* Elem = new (PtrAt(FixedSize)) T(Forward<Arguments>(Args)...);
                ++FixedSize;
                return *Elem;
            }
        }

        constexpr auto PopBack() noexcept -> void
        {
            if (FixedSize > 0)
            {
                --FixedSize;
                if constexpr (not TriviallyDestructible<T>)
                {
                    Slots[FixedSize].Value.~T();
                }
            }
        }

        constexpr auto Clear() noexcept -> void
        {
            if constexpr (not TriviallyDestructible<T>)
            {
                while (FixedSize > 0)
                {
                    --FixedSize;
                    Slots[FixedSize].Value.~T();
                }
            }
            else
            {
                FixedSize = 0;
            }
        }

        // Consteval-safe begin/end iterating over Slots[0 .. FixedSize]
        constexpr auto begin() noexcept -> iterator
        {
            return iterator{Slots};
        }
        constexpr auto begin() const noexcept -> const_iterator
        {
            return const_iterator{Slots};
        }
        constexpr auto end() noexcept -> iterator
        {
            return iterator{Slots + FixedSize};
        }
        constexpr auto end() const noexcept -> const_iterator
        {
            return const_iterator{Slots + FixedSize};
        }
        constexpr auto cbegin() const noexcept -> const_iterator
        {
            return begin();
        }
        constexpr auto cend() const noexcept -> const_iterator
        {
            return end();
        }

        constexpr auto data() noexcept -> T*
        {
            return FixedSize > 0 ? PtrAt(0) : nullptr;
        }
        constexpr auto data() const noexcept -> const T*
        {
            return FixedSize > 0 ? PtrAt(0) : nullptr;
        }
        constexpr auto size() const noexcept -> size_t
        {
            return FixedSize;
        }
        constexpr auto empty() const noexcept -> bool
        {
            return FixedSize == 0;
        }

        constexpr auto Begin() noexcept -> iterator
        {
            return begin();
        }
        constexpr auto Begin() const noexcept -> const_iterator
        {
            return begin();
        }
        constexpr auto End() noexcept -> iterator
        {
            return end();
        }
        constexpr auto End() const noexcept -> const_iterator
        {
            return end();
        }
        constexpr auto Size() const noexcept -> size_t
        {
            return FixedSize;
        }
        constexpr auto CBegin() const noexcept -> const_iterator
        {
            return begin();
        }
        constexpr auto CEnd() const noexcept -> const_iterator
        {
            return end();
        }
        constexpr auto Empty() const noexcept -> bool
        {
            return FixedSize == 0;
        }

        constexpr auto&& operator[](this auto&& Self, size_t Index) noexcept
        {
            return ForwardLike<decltype(Self)>(Self.Slots[Index].Value);
        }

        constexpr auto&& Front(this auto&& Self) noexcept
        {
            return ForwardLike<decltype(Self)>(Self.Slots[0].Value);
        }

        constexpr auto&& Back(this auto&& Self) noexcept
        {
            return ForwardLike<decltype(Self)>(Self.Slots[Self.FixedSize - 1].Value);
        }
    };
} // namespace ESTD
