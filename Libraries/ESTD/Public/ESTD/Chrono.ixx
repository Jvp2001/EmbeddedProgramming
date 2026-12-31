//
// Created by mirror on 29/12/2026.
//

module;
#include <compare>

export module ESTD:Chrono;
import :Concepts;
import :Ratio;
import :Compare;
export namespace ESTD::Chrono
{
    template<typename C>
    concept Clock =
            requires
            {
                typename C::TimePoint;

                {
                    C::Now()
                } -> SameAs<typename C::TimePoint>;
            } and
            SameAs<typename C::Representation, typename C::Duration::Representation> and
            SameAs<typename C::Period, typename C::Duration::Period> and
            SameAs<typename C::Duration, typename C::TimePoint::Duration> and
            SameAs<decltype(C::IsSteady), const bool>;

    template<class C, class D>
    class TimePoint
    {
    public:
        using Duration = D;

        constexpr TimePoint() = default;
        constexpr explicit TimePoint(D Epoch) : Epoch(Epoch)
        {
        }

        constexpr auto TimeSinceEpoch() const -> D
        {
            return Epoch;
        }

        friend constexpr auto operator-(TimePoint A, TimePoint B) -> D
        {
            return A.Epoch - B.Epoch;
        }
        friend constexpr auto operator+(TimePoint A, D Rhs) -> TimePoint
        {
            return TimePoint(A.Epoch + Rhs);
        }
        friend constexpr auto operator-(TimePoint A, D Rhs) -> TimePoint
        {
            return TimePoint(A.Epoch - Rhs);
        }
        friend constexpr auto operator<=>(TimePoint, TimePoint) = default;
        friend constexpr auto operator==(TimePoint A, TimePoint B) -> bool = default;

    private:
        D Epoch{};
    };
    template<class Rep, class P = Ratio<1>>
    class Duration
    {
    public:
        using Representation = Rep;
        using Period = P;

        constexpr Duration() = default;
        constexpr explicit Duration(Rep Ticks) : Ticks(Ticks)
        {
        }

        // Implicit only if no precision or width is lost, e.g. s -> ms
        template<class R2, class P2>
            requires(RatioDivide<P2, Period>::Denominator == 1 and sizeof(R2) <= sizeof(Rep))
        constexpr Duration(Duration<R2, P2> Other) :
            Ticks(static_cast<Rep>(Other.Count()) * RatioDivide<P2, Period>::Numerator)
        {
        }

        constexpr auto Count() const
        {
            return Ticks;
        }
        friend constexpr auto operator+(Duration A, Duration B) -> Duration
        {
            return Duration(A.Ticks + B.Ticks);
        }
        friend constexpr auto operator-(Duration A, Duration B) -> Duration
        {
            return Duration(A.Ticks - B.Ticks);
        }
        friend constexpr auto operator<=>(Duration, Duration) = default;
        friend constexpr auto operator==(Duration, Duration) -> bool = default;

    private:
        Rep Ticks;
    };

    template<class To, class R, class P>
    constexpr auto DurationCast(Duration<R, P> D) -> To
    {
        using F = RatioDivide<P, typename To::Period>;
        return To{static_cast<To::Representation>(static_cast<int64>(D.Count()) * F::Numerator / F::Denominator)};
    }

    using Microseconds = Duration<int64, Micro>;
    using Milliseconds = Duration<int64, Milli>;
    using Seconds = Duration<int64>;

    class SteadyClock
    {
    public:
        using Duration = Milliseconds;
        using Representation = Duration::Representation;
        using Period = Duration::Period;
        using TimePoint = Chrono::TimePoint<SteadyClock, Duration>;
        static constexpr bool IsSteady{true};

        static constexpr auto Tick() noexcept -> void
        {
            const uint32 Next{Low + 1};
            Low = Next;
            if (Next == 0)
            {
                High = High + 1;
            }
        }
        static constexpr auto Now() noexcept -> TimePoint
        {
            uint32 H, L;
            do
            {
                H = High;
                L = Low;
            } while (H not_eq High);

            return TimePoint{Duration{static_cast<int64>((static_cast<uint64>(H) << 32) bitor L)}};
        }

        static constexpr auto GetDeltaTimeSince(TimePoint Start)
        {
            const auto Current = Now();
            return Start < Current ? Current - Start : Duration{0};
        }

    private:
        static inline constinit volatile uint32 Low{};
        static inline constinit volatile uint32 High{};
    };


    static_assert(Clock<SteadyClock>);

    template<Clock C>
    class Timer
    {
    public:
        explicit Timer(typename C::Duration Length) noexcept : Start(C::Now()), Length(Length)
        {
        }

        auto HasElapsed() const noexcept -> bool
        {
            return C::Now() - Start >= Length;
        }

        explicit operator bool() const noexcept
        {
            return HasElapsed();
        }

    private:
        typename C::TimePoint Start;
        typename C::Duration Length;
    };
    using SteadyTimer = Timer<SteadyClock>;
} // namespace ESTD::Chrono
export namespace ESTD::inline Literals::inline ChronoLiterals
{
    consteval auto operator""_us(uint64 Value) -> Chrono::Microseconds
    {
        return Chrono::Microseconds{static_cast<int64>(Value)};
    }
    consteval auto operator""_ms(uint64 Value) -> Chrono::Milliseconds
    {
        return Chrono::Milliseconds{static_cast<int64>(Value)};
    }
    consteval auto operator""_s(uint64 Value) -> Chrono::Seconds
    {
        return Chrono::Seconds{static_cast<int64>(Value)};
    }


}
