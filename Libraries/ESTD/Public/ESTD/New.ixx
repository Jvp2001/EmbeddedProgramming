//
// Created by mirror on 19/12/2026.
//

export module ESTD:New;
import :BaseTypes;
export inline auto operator new(size_t, void* Ptr) noexcept -> void* { return Ptr; }
