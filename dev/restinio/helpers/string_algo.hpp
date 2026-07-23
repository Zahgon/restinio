/*
 * RESTinio
 */

/*!
 * @file
 * @brief Various string-related algorithms.
 *
 * @since v.0.6.1
 */

#pragma once

#include <restinio/string_view.hpp>
#include <restinio/compiler_features.hpp>

namespace restinio
{

namespace string_algo
{

[[nodiscard]]
inline bool starts_with(
	const string_view_t & where,
	const string_view_t & what ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

[[nodiscard]]
inline bool ends_with(
	const string_view_t & where,
	const string_view_t & what ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace string_algo */

} /* namespace restinio */

