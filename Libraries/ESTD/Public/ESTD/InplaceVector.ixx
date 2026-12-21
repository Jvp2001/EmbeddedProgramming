//
// Created by mirror on 19/12/2026.
//

export module ESTD:InplaceVector;
import :BaseTypes;
import :Concepts;
import: Move;
namespace ESTD
{
    export template <typename T, size_t Capacity>
    class InplaceVector
    {
    public:
        constexpr InplaceVector() noexcept = default;
    private:
        // Union avoids default-constructing unused elements in constexpr and runtime.
        union Slot
        {
            char Uninit;
            T Value;

            constexpr Slot(): Uninit{} {}
            constexpr ~Slot() = default;
        };

        Slot Slots[Capacity];
        size_t FixedSize {};

        constexpr auto PtrAt(this auto&& Self, size_t Index) noexcept
        {
            return &Self.Slots[Index].Value;
        }


    public:
        constexpr InplaceVector(const InplaceVector& Other) noexcept
        {
            for (size_t Index {0uz}; Index < Other.Size; ++Index)
            {
                new (PtrAt(Index)) T(Other.Slots[Index].Value);
            }
            FixedSize = Other.Size;
        }
         constexpr InplaceVector(InplaceVector&& Other) noexcept
        {
            for (size_t Index {0uz}; Index < Other.Size; ++Index)
            {
                new (PtrAt(Index)) T(static_cast<T&&>(Other.Slots[Index].Value));
            }
            FixedSize = Other.Size;
            Other.Clear();
        }


        constexpr  ~InplaceVector() noexcept requires(TriviallyDestructible<T>) = default;

        template <typename... Arguments>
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
        template <typename... Arguments>
        constexpr auto EmplaceBack(Arguments&&... Args) noexcept -> T&
        {
            if consteval
            {
                if (FixedSize >= Capacity)
                    __builtin_trap();
            }

            T* Elem = new (PtrAt(FixedSize)) T(Forward<Arguments>(Args)...);
            ++FixedSize;
            return Elem;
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
                Slots = 0;
            }
        }


        // std naming convention member functions. So this container can be used with the standard library, if needed.
        constexpr auto begin() noexcept -> T* {return Capacity > 0 ? PtrAt(0) : nullptr; }
        constexpr auto begin() const noexcept -> const T* {return Capacity > 0 ? PtrAt(0) : nullptr; }
        constexpr auto end() const noexcept -> const T* { return begin() + FixedSize; }
        constexpr auto end() noexcept -> T* { return begin() + FixedSize; }
        constexpr auto size() const noexcept -> size_t { return FixedSize; }
        constexpr auto cbegin() const noexcept -> const T* { return begin(); }
        constexpr auto cend() const noexcept -> const T* { return end(); }
        constexpr auto empty() const noexcept -> bool { return FixedSize == 0; }


        constexpr auto Begin() const noexcept -> T* { return begin(); }
        constexpr auto End() const noexcept -> T* { return end(); }
        constexpr auto Size() const noexcept -> size_t { return FixedSize; }
        constexpr auto CBegin() const noexcept -> const T* { return begin(); }
        constexpr auto CEnd() const noexcept -> const T* { return end(); }
        constexpr auto Empty() const noexcept -> bool { return FixedSize == 0; }

        constexpr auto operator[](size_t Index) noexcept -> T& { return Slots[Index].Value; }
        constexpr auto operator[](size_t Index) const noexcept -> const T& { return Slots[Index].Value; }

        constexpr auto Front(this auto&& Self, size_t Index) noexcept
        {
            return static_cast<decltype(Self)&&>(Self).Slots[Index].Value;
        }
        constexpr auto Back(this auto&& Self) noexcept
        {
            return static_cast<decltype(Self)&&>(Self).Slots[Self.Size() - 1].Value;
        }






    };
}

