/*
 * RESTinio
 */

/*!
 * @file
 * @brief Stuff related to value of Connection HTTP-field.
 *
 * @since v.0.6.9
 */

#pragma once

#include <restinio/helpers/http_field_parsers/basics.hpp>

namespace restinio
{

namespace http_field_parsers
{

//
// connection_value_t
//
/*!
 * @brief Tools for working with the value of Connection HTTP-field.
 *
 * This struct represents parsed value of HTTP-field Connection
 * (see https://tools.ietf.org/html/rfc7230#section-6):
@verbatim
Connection        = 1#connection-option
connection-option = token
@endverbatim
 *
 * @note
 * Connection options are converted to lower case during the parsing.
 *
 * @since v.0.6.9
 */
struct connection_value_t
{
	using value_container_t = std::vector< std::string >;

	value_container_t values;

	/*!
	 * @brief A factory function for a parser of Connection value.
	 *
	 * @since v.0.6.9
	 */
	[[nodiscard]]
	static auto
	make_parser()
	{ __builtin_trap() /* STUB: not implemented */; }

	/*!
	 * @brief An attempt to parse Connection HTTP-field.
	 *
	 * @since v.0.6.9
	 */
	[[nodiscard]]
	static expected_t< connection_value_t, restinio::easy_parser::parse_error_t >
	try_parse( string_view_t what )
	{ __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace http_field_parsers */

} /* namespace restinio */

