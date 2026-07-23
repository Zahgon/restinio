/*
 * RESTinio
 */

/*!
 * @file
 * @brief Stuff related to value of Authorization HTTP-field.
 *
 * @since v.0.6.7
 */

#pragma once

#include <restinio/helpers/http_field_parsers/basics.hpp>

#include <iostream>
#include <variant>

namespace restinio
{

namespace http_field_parsers
{

namespace authorization_details
{

namespace hfp_impl = restinio::http_field_parsers::impl;

//
// is_token68_char_predicate_t
//
/*!
 * @brief A preducate for symbol_producer_template that checks that
 * a symbol can be used inside token68 from RFC7235.
 *
 * @since v.0.6.7
 */
struct is_token68_char_predicate_t
	: protected hfp_impl::is_alphanum_predicate_t
{
	using base_type_t = hfp_impl::is_alphanum_predicate_t;

	[[nodiscard]]
	bool
	operator()( const char actual ) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// token68_symbol_p
//
[[nodiscard]]
inline auto
token68_symbol_p()
{ __builtin_trap() /* STUB: not implemented */; }

//
// token68_t
//
/*!
 * @brief A structure for holding a value of token68 from RFC7235.
 *
 * The actual value of token68 is stored as `std::string` inside that
 * struct.
 *
 * @since v.0.6.7
 */
struct token68_t
{
	std::string value;
};

inline std::ostream &
operator<<( std::ostream & to, const token68_t & v )
{ __builtin_trap() /* STUB: not implemented */; }

//
// token68_p
//
[[nodiscard]]
inline auto
token68_p()
{ __builtin_trap() /* STUB: not implemented */; }

} /* authorization_details */

//
// authorization_value_t
//
/*!
 * @brief Tools for working with the value of Authorization HTTP-field.
 *
 * This struct represents parsed value of HTTP-field Authorization
 * (see https://tools.ietf.org/html/rfc7235):
@verbatim
Authorization = credentials

credentials = auth-scheme [ 1*SP ( token68 / [ #auth-param ] ) ]

auth-scheme = token

auth-param = token BWS "=" BWS ( token / quoted-string )

token68 = 1*( ALPHA / DIGIT / "-" / "." / "_" / "~" / "+" / "/" ) *"="
@endverbatim
 *
 * @since v.0.6.7
 */
struct authorization_value_t
{
	//! An indicator of the source form of the value of a parameter.
	enum class value_form_t
	{
		//! The value of a parameter was specified as token.
		token,
		//! The value of a parameter was specified as quoted_string.
		quoted_string
	};

	//! A storage for the value of a parameter.
	struct param_value_t
	{
		//! The value of a parameter.
		std::string value;
		//! How this value was represented: as a token, or a quoted string?
		value_form_t form;
	};

	//! A storage for a parameter with a name and a value.
	struct param_t
	{
		//! The name of a parameter.
		std::string name;
		//! The value of a parameter.
		param_value_t value;
	};

	//! Type of container for holding parameters.
	using param_container_t = std::vector< param_t >;

	//! Type for holding a value of token68 from RFC7235.
	using token68_t = authorization_details::token68_t;

	//! Type for holding a parameter for authorization.
	using auth_param_t = std::variant< token68_t, param_container_t >;

	//! A value of auth-scheme.
	std::string auth_scheme;
	//! A parameter for authorization.
	/*!
	 * @note
	 * It can be empty.
	 */
	auth_param_t auth_param;

	/*!
	 * @brief A factory function for a parser of Authorization value.
	 *
	 * @since v.0.6.7
	 */
	[[nodiscard]]
	static auto
	make_parser()
	{ __builtin_trap() /* STUB: not implemented */; }

	/*!
	 * @brief An attempt to parse Authorization HTTP-field.
	 *
	 * @since v.0.6.7
	 */
	[[nodiscard]]
	static expected_t<
			authorization_value_t,
			restinio::easy_parser::parse_error_t >
	try_parse( string_view_t what )
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// Various helpers for dumping values to std::ostream.
//
inline std::ostream &
operator<<(
	std::ostream & to,
	const authorization_value_t::param_value_t & v )
{ __builtin_trap() /* STUB: not implemented */; }

inline std::ostream &
operator<<(
	std::ostream & to,
	const authorization_value_t::param_t & v )
{ __builtin_trap() /* STUB: not implemented */; }

inline std::ostream &
operator<<(
	std::ostream & to,
	const authorization_value_t::auth_param_t & p )
{ __builtin_trap() /* STUB: not implemented */; }

inline std::ostream &
operator<<(
	std::ostream & to,
	const authorization_value_t & v )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace http_field_parsers */

} /* namespace restinio */

