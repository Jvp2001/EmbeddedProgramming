//
// Created by mirror on 19/12/2026.
//

export module ESTD:Meta;
import :BaseTypes;
import :Vector;
import :InitializerList;
import :StringView;
import :Concepts;
import :Iterators;
import :Span;

namespace std
{
    using string_view = ESTD::StringView;
    template<typename T>
    using vector = ESTD::Vector<T>;
    template<typename T>
    using initializer_list = ESTD::InitializerList<T>;
    using size_t = ESTD::size_t;

    template<typename T>
    using span = ESTD::Span<T>;

    namespace meta
    {
        using info = decltype(^^int);

        struct member_offset
        {
            ptrdiff_t bytes;
            ptrdiff_t bits;

            constexpr auto total_bits() const noexcept -> ptrdiff_t
            {
                return bytes * __CHAR_BIT__ + bits;
            }
        };

        struct access_context
        {
            info scope_;
            info designator_;

            static consteval auto current() noexcept -> access_context;

            static consteval auto unchecked() noexcept -> access_context
            {
                return {info {}, info {}};
            }
        };

        template<typename R>
        concept meta_range = requires(R& r)
        {
            r.begin();
            r.end();
        };

        // Extract the element type directly from *r.begin() (zero iterator_traits needed!)
        template<meta_range R>
        using meta_range_value_t = ESTD::RemoveCVRef_T<decltype(*static_cast<R *>(nullptr)->begin())>;
        template<class _Rg>
        concept reflection_range = meta_range<_Rg>
                                   && ESTD::SameAs<ESTD::RangeValue_T<_Rg>, info>
                                   && ESTD::SameAs<ESTD::RemoveCVRef_T<ESTD::RangeReference_T<_Rg> >, info>;


        // Compiler-Intercepted Consteval Metafunctions. This cannot be explicitly implemented.
        consteval auto members_of(info type, access_context ctx) noexcept -> vector<info>;

        consteval auto nonstatic_data_members_of(info type, access_context ctx) noexcept -> vector<info>;

        consteval auto static_data_members_of(info type, access_context ctx) noexcept -> vector<info>;

        consteval auto enumerators_of(info type) noexcept -> vector<info>;

        consteval auto annotations_of(info type) noexcept -> vector<info>;

        consteval auto annotations_of_with_type(info item, info type) noexcept -> vector<info>;

        consteval auto size_of(info entity) -> size_t;

        consteval auto alignment_of(info entity) -> size_t;

        consteval auto bit_size_of(info entity) -> size_t;

        consteval auto offset_of(info entity) -> member_offset;

        consteval auto identifier_of(info entity) -> string_view;

        consteval auto has_identifier(info entity) -> bool;

        consteval auto is_bit_field(info entity) -> bool;

        consteval auto type_of(info entity) -> info;

        consteval auto type_of(info entity) -> info;

        consteval auto dealias(info entity) -> info;

        template<typename T>
        consteval auto extract(info entity) -> T;

        template<meta_range Range>
        consteval auto reflect_constant_string() -> info;

        template<meta_range Range>
        consteval auto reflect_constant_array() -> info;

        template<meta_range Range>
        consteval span<const meta_range_value_t<Range>> define_static_array(Range&& r);

        // {
        //     using T = ESTD::RangeValue_T<Range>;
        //     auto Array = reflect_constant_array(R);
        //     auto Type = meta::type_of(Array);
        //     if constexpr (ESTD::SizedSentinelFor<>)
        // }
        //
        // namespace Detail
        // {
        //     template <ESTD::Ranges::InputRange Rg>
        //     concept StaticallySized =
        //         requires (Rg&& R)
        //     {
        //         static_cast<char(*)[static_cast<size_t>(Rg)>(&R);
        //     }
        // }
        consteval auto define_static_string(string_view sv) -> string_view;

        // [meta.reflection.substitute], reflection substitution

        template<reflection_range _Rg = initializer_list<info> >
        consteval bool can_substitute(info, _Rg&&);

        template<reflection_range _Rg = initializer_list<info> >
        consteval info substitute(info, _Rg&&);

        // [meta.reflection.result], expression result reflection
        template<typename _Tp>
            requires (ESTD::CopyConstructible<_Tp>)
        consteval info reflect_constant(_Tp);

        template<typename _Tp>
            requires (!ESTD::IsFunction_V<ESTD::RemoveReference_T<_Tp> >)
        consteval info reflect_object(_Tp&);

        template<typename _Tp>
            requires (ESTD::IsFunction_V<ESTD::RemoveReference_T<_Tp> >)
        consteval info reflect_function(_Tp&);

        // [meta.reflection.array], promoting to static storage arrays
        template<ESTD::InputRange _Rg>
        consteval info reflect_constant_string(_Rg&&);

        template<ESTD::InputRange _Rg>
        consteval info reflect_constant_array(_Rg&&);


        consteval bool is_data_member_spec(info);

        template<reflection_range _Rg = initializer_list<info> >
        consteval info define_aggregate(info, _Rg&&);

        // associated with [meta.unary.cat], primary type categories
        consteval bool is_void_type(info);

        consteval bool is_null_pointer_type(info);

        consteval bool is_integral_type(info);

        consteval bool is_floating_point_type(info);

        consteval bool is_array_type(info);

        consteval bool is_pointer_type(info);

        consteval bool is_lvalue_reference_type(info);

        consteval bool is_rvalue_reference_type(info);

        consteval bool is_member_object_pointer_type(info);

        consteval bool is_member_function_pointer_type(info);

        consteval bool is_enum_type(info);

        consteval bool is_union_type(info);

        consteval bool is_class_type(info);

        consteval bool is_function_type(info);

        consteval bool is_reflection_type(info);

        // associated with [meta.unary.comp], composite type categories
        consteval bool is_reference_type(info);

        consteval bool is_arithmetic_type(info);

        consteval bool is_fundamental_type(info);

        consteval bool is_object_type(info);

        consteval bool is_scalar_type(info);

        consteval bool is_compound_type(info);

        consteval bool is_member_pointer_type(info);

        // associated with [meta.unary.prop], type properties
        consteval bool is_const_type(info);

        consteval bool is_volatile_type(info);

        consteval bool is_trivially_copyable_type(info);

        consteval bool is_standard_layout_type(info);

        consteval bool is_empty_type(info);

        consteval bool is_polymorphic_type(info);

        consteval bool is_abstract_type(info);

        consteval bool is_final_type(info);

        consteval bool is_aggregate_type(info);
#if __glibcxx_is_structural >= 202603L
        consteval bool is_structural_type(info);
#endif
        consteval bool is_signed_type(info);

        consteval bool is_unsigned_type(info);

        consteval bool is_bounded_array_type(info);

        consteval bool is_unbounded_array_type(info);

        consteval bool is_scoped_enum_type(info);

        template<reflection_range _Rg = initializer_list<info> >
        consteval bool is_constructible_type(info, _Rg&&);

        consteval bool is_default_constructible_type(info);

        consteval bool is_copy_constructible_type(info);

        consteval bool is_move_constructible_type(info);

        consteval bool is_assignable_type(info, info);

        consteval bool is_copy_assignable_type(info);

        consteval bool is_move_assignable_type(info);

        consteval bool is_swappable_with_type(info, info);

        consteval bool is_swappable_type(info);

        consteval bool is_destructible_type(info);

        template<reflection_range _Rg = initializer_list<info> >
        consteval bool is_trivially_constructible_type(info, _Rg&&);

        consteval bool is_trivially_default_constructible_type(info);

        consteval bool is_trivially_copy_constructible_type(info);

        consteval bool is_trivially_move_constructible_type(info);

        consteval bool is_trivially_assignable_type(info, info);

        consteval bool is_trivially_copy_assignable_type(info);

        consteval bool is_trivially_move_assignable_type(info);

        consteval bool is_trivially_destructible_type(info);

        template<reflection_range _Rg = initializer_list<info> >
        consteval bool is_nothrow_constructible_type(info, _Rg&&);

        consteval bool is_nothrow_default_constructible_type(info);

        consteval bool is_nothrow_copy_constructible_type(info);

        consteval bool is_nothrow_move_constructible_type(info);

        consteval bool is_nothrow_assignable_type(info, info);

        consteval bool is_nothrow_copy_assignable_type(info);

        consteval bool is_nothrow_move_assignable_type(info);

        consteval bool is_nothrow_swappable_with_type(info, info);

        consteval bool is_nothrow_swappable_type(info);

        consteval bool is_nothrow_destructible_type(info);

        consteval bool is_implicit_lifetime_type(info);

        consteval bool has_virtual_destructor(info);

        consteval bool has_unique_object_representations(info);

        consteval bool reference_constructs_from_temporary(info, info);

        consteval bool reference_converts_from_temporary(info, info);

        // associated with [meta.unary.prop.query], type property queries
        consteval size_t rank(info);

        consteval size_t extent(info, unsigned = 0);

        // associated with [meta.rel], type relations
        consteval bool is_same_type(info, info);

        consteval bool is_base_of_type(info, info);

        consteval bool is_virtual_base_of_type(info, info);

        consteval bool is_convertible_type(info, info);

        consteval bool is_nothrow_convertible_type(info, info);

        consteval bool is_layout_compatible_type(info, info);

        consteval bool is_pointer_interconvertible_base_of_type(info, info);
    }
}

export namespace ESTD::Meta
{
    using Info = std::meta::info;
    using Offset = std::size_t;
    using Access = std::meta::access_context;

    // Static array of all non-static members of T (usable inside 'template for')
    template<typename T>
    consteval auto MembersOf()
    {
        return std::meta::define_static_array(
            std::meta::nonstatic_data_members_of(^^T, Access::unchecked())
        );
    }

    // Static array of all enumerators of an enum T
    template<typename Enum>
    constexpr auto EnumeratorsOf()
    {
        return std::meta::define_static_array(
            std::meta::enumerators_of(^^Enum)
        );
    }

    // Layout and bitfield queries.
    consteval auto BitSizeOf(Info Entity) -> ptrdiff_t
    {
        return std::meta::bit_size_of(Entity);
    }

    consteval auto BitOffsetOf(Info Entity) -> ptrdiff_t
    {
        return std::meta::offset_of(Entity).total_bits();
    }

    consteval auto ByteSizeOf(Info Entity) -> ptrdiff_t
    {
        return std::meta::size_of(Entity);
    }

    // Compile-time identifier query ( returns static string_view )
    consteval auto NameOf(Info Entity) -> std::string_view
    {
        return std::meta::define_static_string(
            std::meta::identifier_of(Entity)
        );
    }

    template<typename T>
    consteval auto NameOf() -> std::string_view
    {
        return NameOf(^^T);
    }

    // Annotation queries
    template<typename Tag>
    consteval auto AnnotationsOf(Info Entity)
    {
        return std::meta::define_static_array(
            std::meta::annotations_of_with_type(Entity, ^^Tag)
        );
    }

    template<typename Tag>
    consteval auto HasAnnotation(Info Entity) -> bool
    {
        return AnnotationsOf<Tag>(Entity).size() > 0;
    }

    template<typename T>
    consteval auto Extract(Info Entity) -> T
    {
        return std::meta::extract<T>(Entity);
    }

    // Zero-overhead member visitor using C++26 'template for'.
    template<typename T, typename Fn>
    constexpr auto ForEachMember(T&& Obj, Fn&& Function)
    {
        using CleanT = RemoveCVRef_T<T>;
        constexpr auto Members = MembersOf<CleanT>();

        template for (constexpr auto Field: Members)
        {
            Fn(Field, Move<T &&>(Obj).[: Field :]);
        }
    }
}
