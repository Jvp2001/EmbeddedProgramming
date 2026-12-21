//
// Created by mirror on 19/12/2026.
//

export module ESTD:Functional;
import :BaseTypes;
import : TypeTraits;
import : Concepts;
import :Move;

namespace ESTD
{
    // Tag for binding stateless functions / member function pointers with zero state storage
    export template<auto V>
    struct NonType_T
    {
        explicit NonType_T() = default;
    };

    export template<typename Signature>
    class FunctionRef;

    template<typename R, typename... Arguments, bool NoExcept>
    class FunctionRef<R(Arguments...) noexcept(NoExcept)>
    {
        template<typename T>
        using Clean_T = RemoveCVRef_T<T>;

    public:
        constexpr FunctionRef() noexcept = default;

        constexpr FunctionRef(nullptr_t) noexcept = delete;

        // Construct from any callable object / capturing lambda (lvalue reference)
        template<typename Fn>
            requires (not SameAs<Clean_T<Fn>, FunctionRef>) and Pointer<Clean_T<Fn> > and Invocable<Fn &, Arguments...>
                     and
                     (not NoExcept or NoThrowInvocable<Fn &, Arguments...>)
        constexpr FunctionRef(Fn& Function) noexcept
        {
            Storage.ObjPtr = const_cast<void *>(static_cast<const volatile void *>(&Function));
            Thunk = [](RefStorage S, Arguments&&... Args) noexcept(NoExcept)
            {
                auto& F = *static_cast<Fn *>(S.ObjPtr);
                if constexpr (SameAs<R, void>)
                {
                    F(Forward<Arguments>(Args)...);
                }
                else
                {
                    return F(Forward<Arguments>(Args)...);
                }
            };
        }

        // Construct from a raw function pointer: R2(*)(Args...)
        // Construct from any callable object / capturing lambda (lvalue reference)
        template<typename Fn>
            requires (Pointer<Clean_T<Fn> > and Invocable<Fn &, Arguments...> and
                      (not NoExcept or NoThrowInvocable<Fn &, Arguments...>))
        constexpr FunctionRef(Fn Function) noexcept
        {
            Storage.ObjPtr = reinterpret_cast<void (*)()>(&Function);

            Thunk = [](RefStorage S, Arguments&&... Args) noexcept(NoExcept)
            {
                auto& F = *static_cast<Fn *>(S.ObjPtr);
                if constexpr (SameAs<R, void>)
                {
                    F(Forward<Arguments>(Args)...);
                    return;
                }

                return F(Forward<Arguments>(Args)...);
            };
        }

        // C++26 NonType<&FreeFn> constructor (stateless function baked into thunk!)
        template<auto Fn>
            requires (Invocable<decltype(Fn) &, Arguments...> and
                      (not NoExcept or NoThrowInvocable<decltype(Fn) &, Arguments...>))
        constexpr FunctionRef(NonType_T<Fn>) noexcept
        {
            Storage.ObjPtr = nullptr;
            Thunk = [](RefStorage, Arguments&&... Args) noexcept(NoExcept)
            {
                if constexpr (SameAs<R, void>)
                {
                    Fn(Forward<Arguments>(Args)...);
                    return;
                }
                return Fn(Forward<Arguments>(Args)...);
            };
        }

        // C++26 NonType<&Class::Method> + object pointer (binds 'this' without allocating!)
        template<auto MemberFunction, typename Object>
            requires (Invocable<decltype(MemberFunction), Object *, Arguments...> and
                      (not NoExcept or NoThrowInvocable<decltype(MemberFunction), Object *,
                          Arguments...>)
            )
        constexpr FunctionRef(NonType_T<MemberFunction>, Object* Obj) noexcept
        {
            Storage.ObjPtr = const_cast<void *>(static_cast<const volatile void *>(Obj));
            Thunk = [](RefStorage S, Arguments&&... Args) noexcept(NoExcept)
            {
                auto Self = static_cast<Object *>(S.ObjPtr);
                if constexpr (SameAs<R, void>)
                {
                    Self->*MemberFunction(Forward<Arguments>(Args)...);
                }
                else
                {
                    return (Self->*MemberFunction)(Forward<Arguments>(Args)...);
                }
            };
        }
        // Observers & Invocation
        constexpr explicit operator bool() const noexcept
        {
            return Thunk not_eq nullptr;
        }
        constexpr auto operator()(Arguments&&... Args) noexcept(NoExcept)
        {
            return Thunk(Storage, Forward<Arguments>(Args)...);
        }

    private:
        union RefStorage
        {
            void* ObjPtr;
            const void* ConstObjPtr;

            void (* FnPtr)();
        };

        using ThunkFn = R (*)(RefStorage, Arguments&&...) noexcept(NoExcept);

        RefStorage Storage;
        ThunkFn Thunk {};
    };
}
