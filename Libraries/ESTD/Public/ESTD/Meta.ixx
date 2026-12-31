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
import :Array;
import :Functional;


extern "C++"
{
    namespace std
    {
        namespace ranges
        {
            struct __begin_fn
            {
                template<typename R>
                    requires requires(R&& r) { static_cast<R&&>(r).begin(); }
                constexpr auto operator()(R&& r) const noexcept -> decltype(auto)
                {
                    return static_cast<R&&>(r).begin();
                }

                template<typename T, ESTD::size_t N>
                constexpr auto operator()(T (&arr)[N]) const noexcept -> T*
                {
                    return arr;
                }
            };

            struct __end_fn
            {
                template<typename R>
                    requires requires(R&& r) { static_cast<R&&>(r).end(); }
                constexpr auto operator()(R&& r) const noexcept -> decltype(auto)
                {
                    return static_cast<R&&>(r).end();
                }

                template<typename T, ESTD::size_t N>
                constexpr auto operator()(T (&arr)[N]) const noexcept -> T*
                {
                    return arr + N;
                }
            };
            inline constexpr __begin_fn begin{};
            inline constexpr __end_fn end{};

            template<typename R>
            using iterator_t = decltype(ranges::begin(ESTD::Declval<R&>()));

            template<typename R>
            using sentinel_t = decltype(ranges::end(ESTD::Declval<R&>()));

            template<typename R>
            using range_reference_t = decltype(*ranges::begin(ESTD::Declval<R&>()));

            template<typename R>
            using range_value_t = ESTD::RemoveCVRef_T<range_reference_t<R>>;
        } // namespace ranges


#ifndef __cpp_lib_string_view
        using string_view = ESTD::StringView;
#endif

        template<typename T>
        using span = ESTD::Span<T>;

        export template<typename T, typename Allocator = void>
        struct vector : ESTD::Vector<T, 256>
        {
            using ESTD::Vector<T, 256>::Vector;
        };
        export template<typename T, ESTD::size_t N>
        struct array : ESTD::Array<T, N>
        {
            using ESTD::Array<T, N>::Array;
        };

#ifndef __cpp_lib_span
        template<typename T>
        using span = ESTD::Span<T>;
#endif

        namespace meta
        {
            using info = decltype(^^int);

            struct member_offset
            {
                ESTD::ptrdiff_t bytes;
                ESTD::ptrdiff_t bits;

                constexpr auto total_bits() const noexcept -> ESTD::ptrdiff_t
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
                    return {info{}, info{}};
                }
            };

            template<typename R>
            concept meta_range = requires(R& r)
            {
                std::ranges::begin(r);
                std::ranges::end(r);
            };

            // Extract the element type directly from *r.begin() (zero iterator_traits needed!)
            template<meta_range R>
            using meta_range_value_t = ESTD::RemoveCVRef_T<decltype(*std::ranges::begin(ESTD::Declval<R&>()))>;
            template<class _Rg>
            concept reflection_range = meta_range<_Rg> && ESTD::SameAs<ESTD::RangeValue_T<_Rg>, info> &&
                                       ESTD::SameAs<ESTD::RemoveCVRef_T<ESTD::RangeReference_T<_Rg>>, info>;


            // Compiler-Intercepted Consteval Metafunctions. This cannot be explicitly implemented.
            consteval auto members_of(info type, access_context ctx) noexcept -> vector<info>;

            consteval auto nonstatic_data_members_of(info type, access_context ctx) noexcept -> vector<info>;

            consteval auto static_data_members_of(info type, access_context ctx) noexcept -> vector<info>;

            consteval auto enumerators_of(info type) noexcept -> vector<info>;

            consteval auto annotations_of(info type) noexcept -> vector<info>;

            consteval auto annotations_of_with_type(info item, info type) noexcept -> vector<info>;

            consteval auto size_of(info entity) -> ESTD::size_t;

            consteval auto alignment_of(info entity) -> ESTD::size_t;

            consteval auto bit_size_of(info entity) -> ESTD::size_t;

            consteval auto offset_of(info entity) -> member_offset;

            consteval auto identifier_of(info entity) -> string_view;

            consteval auto has_identifier(info entity) -> bool;

            consteval auto is_bit_field(info entity) -> bool;

            consteval auto type_of(info entity) -> info;

            consteval auto type_of(info entity) -> info;

            consteval auto dealias(info entity) -> info;

            template<typename T>
            consteval auto extract(info entity) -> T;

            // [meta.reflection.substitute], reflection substitution

            template<reflection_range _Rg = initializer_list<info>>
            consteval bool can_substitute(info, _Rg&&);

            template<reflection_range _Rg = initializer_list<info>>
            consteval info substitute(info, _Rg&&);

            // [meta.reflection.result], expression result reflection
            template<typename _Tp>
                requires(ESTD::CopyConstructible<_Tp>)
            consteval info reflect_constant(_Tp);

            template<typename _Tp>
                requires(!ESTD::IsFunction_V<ESTD::RemoveReference_T<_Tp>>)
            consteval info reflect_object(_Tp&);

            template<typename _Tp>
                requires(ESTD::IsFunction_V<ESTD::RemoveReference_T<_Tp>>)
            consteval info reflect_function(_Tp&);

            // [meta.reflection.array], promoting to static storage arrays
            template<meta_range _Rg>
            consteval info reflect_constant_string(_Rg&&);

            template<meta_range _Rg>
            consteval info reflect_constant_array(_Rg&&);


            consteval bool is_data_member_spec(info);

            template<reflection_range _Rg = initializer_list<info>>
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

            template<reflection_range _Rg = initializer_list<info>>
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

            template<reflection_range _Rg = initializer_list<info>>
            consteval bool is_trivially_constructible_type(info, _Rg&&);

            consteval bool is_trivially_default_constructible_type(info);

            consteval bool is_trivially_copy_constructible_type(info);

            consteval bool is_trivially_move_constructible_type(info);

            consteval bool is_trivially_assignable_type(info, info);

            consteval bool is_trivially_copy_assignable_type(info);

            consteval bool is_trivially_move_assignable_type(info);

            consteval bool is_trivially_destructible_type(info);

            template<reflection_range _Rg = initializer_list<info>>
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
            consteval ESTD::size_t rank(info);

            consteval ESTD::size_t extent(info, unsigned = 0);

            // associated with [meta.rel], type relations
            consteval bool is_same_type(info, info);

            consteval bool is_base_of_type(info, info);

            consteval bool is_virtual_base_of_type(info, info);

            consteval bool is_convertible_type(info, info);

            consteval bool is_nothrow_convertible_type(info, info);

            consteval bool is_layout_compatible_type(info, info);

            consteval bool is_pointer_interconvertible_base_of_type(info, info);
        } // namespace meta

        // Not a compiler builtin: built on top of reflect_constant_array.
        template<meta::meta_range Range>
        consteval auto define_static_array(Range&& r) -> span<const meta::meta_range_value_t<Range>>
        {
            using T = meta::meta_range_value_t<Range>;
            const meta::info Array = meta::reflect_constant_array(r);

            // An empty range does not produce a raw array.
            if (meta::is_array_type(meta::type_of(Array)))
            {
                return ESTD::Span<const T>(meta::extract<const T*>(Array), meta::extent(meta::type_of(Array)));
            }
            return {};
        }

        // Inside namespace std::meta (or namespace std):
        template<meta::meta_range Range>
        consteval auto define_static_string(Range&& r) -> std::string_view
        {
            const meta::info Str = meta::reflect_constant_string(r);

            // reflect_constant_string produces a reflection of const char[N] (including null terminator)
            if (meta::is_array_type(meta::type_of(Str)))
            {
                const ESTD::size_t Len = meta::extent(meta::type_of(Str));
                return std::string_view(meta::extract<const char*>(Str), Len > 0 ? Len - 1 : 0);
            }
            return {};
        }


    } // namespace std


    export namespace ESTD::Meta
    {
        using Info = std::meta::info;
        using Offset = size_t;
        using Access = std::meta::access_context;
        template<std::meta::meta_range Range>
        consteval auto DefineStaticArray(Range&& r) -> std::span<const std::meta::meta_range_value_t<Range>>
        {
            using T = std::meta::meta_range_value_t<Range>;
            const Info Array = std::meta::reflect_constant_array(r);

            if (std::meta::is_array_type(std::meta::type_of(Array)))
            {
                return ESTD::Span<const T>{std::meta::extract<const T*>(Array),
                                           std::meta::extent(std::meta::type_of(Array))};
            }
            return {};
        }
        // Static array of all non-static members of T (usable inside 'template for')
        template<typename T>
        consteval auto MembersOf()
        {
            return std::define_static_array(std::meta::nonstatic_data_members_of(^^T, Access::unchecked()));
        }

        // Static array of all enumerators of an enum T
        template<typename Enum>
        consteval auto EnumeratorsOf()
        {
            return std::define_static_array(std::meta::enumerators_of(^^Enum));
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
            return std::define_static_string(std::meta::identifier_of(Entity));
        }
        consteval auto IdentifierOf(Info Entity) -> std::string_view
        {
            return std::meta::identifier_of(Entity);
        }


        template<typename T>
        consteval auto NameOf() -> std::string_view
        {
            return NameOf(^^T);
        }
        template<typename T>
        consteval auto Extract(Info Entity) -> T
        {
            return std::meta::extract<T>(Entity);
        }


        template<typename T>
        consteval auto ValueOf(T Value)
        {
            return Extract<T>(^^Value);
        }
        // ... update MembersOf, EnumeratorsOf, and AnnotationsOf to call DefineStaticArray

        // Annotation queries
        template<typename Tag>
        consteval auto AnnotationsOf(Info Entity)
        {
            return std::define_static_array(std::meta::annotations_of_with_type(Entity, ^^Tag));
        }

        template<typename Tag>
        consteval auto HasAnnotation(Info Entity) -> bool
        {
            return AnnotationsOf<Tag>(Entity).size() > 0;
        }

        template<typename Tag>
        consteval auto GetAnnotation(const Info Entity) -> Tag
        {
            const auto List = AnnotationsOf<Tag>(Entity);
            if (List.empty())
            {
                return Tag{};
            }
            return Extract<Tag>(List[0]);
        }

        template<typename Tag, typename Entity>
        consteval auto GetAnnotation() -> Tag
        {
            return GetAnnotation<Tag>(^^Entity);
        }


        // Zero-overhead member visitor using C++26 'template for'.
        template<typename T, typename Fn>
        constexpr auto ForEachMember(T&& Obj, Fn&& Function)
        {
            using CleanT = RemoveCVRef_T<T>;
            constexpr auto Members = MembersOf<CleanT>();

            template for (constexpr auto Field: Members)
            {
                Function(Field, static_cast<T&&>(Obj).[:Field:]);
            }
        }


        template<Enum TEnum>
        constexpr auto EnumItemName(TEnum Item) -> decltype(IdentifierOf(^^TEnum))
        {
            template for (constexpr auto Field: EnumeratorsOf<TEnum>())
            {
               if ([:Field:] == Item)
               {
                   return IdentifierOf(Field);
               }
            }
            return"";
        }


        // Helpers to stop the auto promotion of constexpr functions to consteval.
        template<typename T>
        consteval auto MemberAtIndex(size_t Index) -> T
        {
            return MembersOf<T>()[Index];
        }


        template<typename T>
        consteval auto IsClassType() -> bool
        {
            return std::meta::is_class_type(^^T);
        }


        template<typename T>
        consteval auto IsEnumType() -> bool
        {
            return std::meta::is_enum_type(^^T);
        }

        consteval auto IsEnumType(const Info Entity) -> bool
        {
            return std::meta::is_enum_type(Entity);
        }

        template <typename T>
        consteval auto FilteredMembersOf(FunctionRef<bool(Info)> Predicate) -> std::vector<Info>
        {
            std::vector<Info> Result;

            ForEachMember<T>([&](auto Member)
            {
                if (Predicate(Member))
                {
                    Result.push_back(Member);
                }
            });
            return Result;
        }

        template<typename T, typename Annotation>
        consteval auto FindMembersOfWithoutAnnotation() -> std::vector<Info>
        {

            return FilteredMembersOf<T>([&](auto Member)
            {
                return not HasAnnotation<Annotation>(Member);
            });
        }


        template<CopyConstructible T>
        consteval auto ReflectConstant(T Value) -> Info
        {
            return std::meta::reflect_constant(Value);
        }
    } // namespace ESTD::Meta
}

// Re-export std symbols so importing modules (Format.ixx, Main.cpp (In testing application) see both std::vector and
// std::ranges
export namespace std
{
    using std::array;
    using std::span;
    using std::string_view;
    using std::vector;

    namespace ranges
    {
        using std::ranges::begin;
        using std::ranges::end;
        using std::ranges::iterator_t;
        using std::ranges::range_reference_t;
        using std::ranges::range_value_t;
        using std::ranges::sentinel_t;
    } // namespace ranges

    namespace meta
    {
        using std::meta::reflect_constant_array;
        using std::meta::reflect_constant_string;
    } // namespace meta
} // namespace std
