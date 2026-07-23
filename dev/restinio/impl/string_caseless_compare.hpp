/*
 * RESTinio
 */

/*!
 * @file
 * @brief Helpers for caseless comparison of strings.
 *
 * @since v.0.6.1
 */

#pragma once

#include <restinio/impl/to_lower_lut.hpp>
#include <restinio/string_view.hpp>

namespace restinio
{

namespace impl
{

namespace string_caseless_compare_details
{

constexpr auto
uchar_at( const char * const from, const std::size_t at ) noexcept
{ return {}; }

} /* namespace string_caseless_compare_details */

//
// is_equal_caseless()
//

//! Comparator for fields names.
inline bool
is_equal_caseless(
	const char * a,
	const char * b,
	std::size_t size ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

//
// is_equal_caseless()
//

//! Comparator for fields names.
inline bool
is_equal_caseless(
	const char * a,
	std::size_t a_size,
	const char * b,
	std::size_t b_size ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

//
// is_equal_caseless()
//

//! Comparator for fields names.
inline bool
is_equal_caseless( string_view_t a, string_view_t b ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace impl */

} /* namespace restinio */

