//
// Created by mirror on 31/12/2026.
//

export module Hardware:ClockGate;
import ESTD;

export namespace Hardware
{
    template<typename T>
    concept ClockGate = requires
    {
        { T::EnableClock() } -> ESTD::AnyOf<void, ESTD::Result<void>>;
    };

    struct NoClockControl
    {
        static constexpr auto EnableClock() noexcept -> void
        {

        }
    };
}
