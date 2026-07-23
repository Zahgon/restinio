/*
 * RESTinio
 */

/*!
 * @file
 * @brief Stuff related to value of User-Agent HTTP-field.
 *
 * @since v.0.6.4
 */

#pragma once

#include <restinio/helpers/http_field_parsers/basics.hpp>

#include <variant>

namespace restinio
{

namespace http_field_parsers
{

//
// user_agent_value_t
//
/*!
 * @brief Tools for working with the value of User-Agent HTTP-field.
 *
 * This struct represents parsed value of HTTP-field User-Agent
 * (see https://tools.ietf.org/html/rfc7231#section-5.5.3):
@verbatim
     User-Agent = product *( RWS ( product / comment ) )

     product         = token ["/" product-version]
     product-version = token
@endverbatim
 *
 * @since v.0.6.4
 */
struct user_agent_value_t
{
	/*!
	 * @brief A type for holding an info about a product.
	 *
	 * @since v.0.6.4
	 */
	struct product_t
	{
		std::string product;
		std::optional<std::string> product_version;
	};

	/*!
	 * @brief A type for holding an info about a product or a comment.
	 *
	 * @since v.0.6.4
	 */
	using tail_item_t = std::variant< product_t, std::string >;

	product_t product;
	std::vector< tail_item_t > tail;

	/*!
	 * @brief A factory function for a parser of User-Agent value.
	 *
	 * @since v.0.6.4
	 */
	[[nodiscard]]
	static auto
	make_parser()
	{ __builtin_trap() /* STUB: not implemented */; }

	/*!
	 * @brief An attempt to parse User-Agent HTTP-field.
	 *
	 * @since v.0.6.4
	 */
	[[nodiscard]]
	static expected_t< user_agent_value_t, restinio::easy_parser::parse_error_t >
	try_parse( string_view_t what )
	{ __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace http_field_parsers */

} /* namespace restinio */

