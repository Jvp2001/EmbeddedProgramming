module;
#include <compare>
export module ESTD:Compare;

export namespace std
{
    using std::strong_ordering;
    using std::weak_ordering;
    using std::partial_ordering;
}

export namespace ESTD
{
    using StrongOrdering = std::strong_ordering;
}