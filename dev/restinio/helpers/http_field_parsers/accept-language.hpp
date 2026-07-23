/*
 * RESTinio
 */

/*!
 * @file
 * @brief Stuff related to value of Accept-Language HTTP-field.
 *
 * @since v.0.6.2
 */

#pragma once

#include <restinio/helpers/http_field_parsers/basics.hpp>

namespace restinio
{

namespace http_field_parsers
{

namespace accept_language_details
{

namespace ep_impl = restinio::easy_parser::impl;
namespace hfp_impl = restinio::http_field_parsers::impl;

[[nodiscard]]
inline auto
make_language_tag_p()
{ __builtin_trap() /* STUB: not implemented */; }

[[nodiscard]]
inline auto
make_language_range_p()
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace accept_language_details */

//
// accept_language_value_t
//
/*!
 * @brief Tools for working with the value of Accept-Language HTTP-field.
 *
 * This struct represents parsed value of HTTP-field Accept-Charset
 * (see https://tools.ietf.org/html/rfc7231#section-5.3.5 and
 * https://tools.ietf.org/html/rfc4647#section-2.1):
@verbatim
Accept-Language = 1#( language-range [ weight ] )
language-range  = (1*8ALPHA *("-" 1*8alphanum)) / "*"
alphanum        = ALPHA / DIGIT
@endverbatim
 *
 * @note
 * Values of `language-range` keep their case during parsing
 * (it means that they are not converted to lower or upper case).
 *
 * @since v.0.6.2
 */
struct accept_language_value_t
{
	struct item_t
	{
		std::string language_range;
		qvalue_t weight{ qvalue_t::maximum };
	};

	using item_container_t = std::vector< item_t >;

	item_container_t languages;

	/*!
	 * @brief A factory function for a parser of Accept-Language value.
	 *
	 * @since v.0.6.2
	 */
	[[nodiscard]]
	static auto
	make_parser()
	{ __builtin_trap() /* STUB: not implemented */; }

	/*!
	 * @brief An attempt to parse Accept-Language HTTP-field.
	 *
	 * @since v.0.6.2
	 */
	[[nodiscard]]
	static expected_t< accept_language_value_t, restinio::easy_parser::parse_error_t >
	try_parse( string_view_t what )
	{ __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace http_field_parsers */

} /* namespace restinio */

