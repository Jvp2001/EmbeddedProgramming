//
// Created by mirror on 24/12/2026.
//
#pragma once

[[nodiscard]] constexpr auto operator new(decltype(sizeof(0)), void* Ptr) noexcept -> void*
{
    return Ptr;
}

[[nodiscard]] constexpr auto operator new[](decltype(sizeof(0)), void* Ptr) noexcept -> void*
{
    return Ptr;
}

constexpr void operator delete(void*, void*) noexcept
{
}
constexpr void operator delete[](void*, void*) noexcept
{
}
