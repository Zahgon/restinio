/*
 * RESTinio
 */

/*!
 * @file
 * @brief Various tools for working with multipart bodies.
 *
 * @since v.0.6.1
 */

#pragma once

#include <restinio/helpers/string_algo.hpp>
#include <restinio/helpers/easy_parser.hpp>
#include <restinio/helpers/http_field_parsers/basics.hpp>
#include <restinio/helpers/http_field_parsers/content-type.hpp>

#include <restinio/http_headers.hpp>
#include <restinio/request_handler.hpp>
#include <restinio/expected.hpp>

#include <restinio/impl/string_caseless_compare.hpp>

#include <restinio/utils/metaprogramming.hpp>

#include <iostream>

namespace restinio
{

namespace multipart_body
{

//
// split_multipart_body
//
/*!
 * @brief Helper function for spliting a multipart body into a serie of
 * separate parts.
 *
 * @return A list of separate parts. This list will be empty if no parts
 * are found or if there is some error in the body format (for example if
 * some part is opened by @a boundary but is not closed properly).
 *
 * @note
 * A user should extract the value of @a boundary should from Content-Type
 * field and modify it proper way (two leading hypens should be added to the
 * value of "boundary" parameter) by him/herself. Helper function
 * detect_boundary_for_multipart_body() can be used for that purpose.
 *
 * Usage example:
 * @code
 * using namespace restinio::multipart_body;
 *
 * const auto boundary = detect_boundary_for_multipart_body(
 * 		req, "multipart", "form-data" );
 * if( boundary )
 * {
 * 	const auto parts = split_multipart_body( req.body(), *boundary );
 * 	for( restinio::string_view_t one_part : parts )
 * 	{
 * 		... // Handling of a part.
 * 	}
 * }
 * @endcode
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline std::vector< string_view_t >
split_multipart_body(
	string_view_t body,
	string_view_t boundary )
{ __builtin_trap() /* STUB: not implemented */; }

//
// parsed_part_t
//
/*!
 * @brief A description of parsed content of one part of a multipart body.
 *
 * @since v.0.6.1
 */
struct parsed_part_t
{
	//! HTTP-fields local for that part.
	/*!
	 * @note
	 * It can be empty if no HTTP-fields are found for that part.
	 */
	http_header_fields_t fields;
	//! The body of that part.
	string_view_t body;
};

namespace impl
{

namespace parser_details
{

using namespace restinio::http_field_parsers;

namespace easy_parser = restinio::easy_parser;

constexpr char CR = '\r';
constexpr char LF = '\n';

//
// body_producer_t
//
/*!
 * @brief A special producer that consumes the whole remaining
 * content from the input stream.
 *
 * @attention
 * This producer can be seen as a hack. It can't be used safely
 * outside the context for that this producer was created. It's because
 * body_producer_t doesn't shift the current position in the input
 * stream.
 *
 * @since v.0.6.1
 */
struct body_producer_t
	:	public easy_parser::impl::producer_tag< string_view_t >
{
	[[nodiscard]]
	expected_t< string_view_t, easy_parser::parse_error_t >
	try_parse( easy_parser::impl::source_t & from ) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// field_value_producer_t
//
/*!
 * @brief A special producer that consumes the rest of the current
 * line in the input stream until CR/LF will be found.
 *
 * @note
 * CR and LF symbols are not consumed from the input stream.
 *
 * @since v.0.6.1
 */
struct field_value_producer_t
	:	public easy_parser::impl::producer_tag< std::string >
{
	[[nodiscard]]
	expected_t< std::string, easy_parser::parse_error_t >
	try_parse( easy_parser::impl::source_t & from ) const
	{ __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace parser_details */

//
// make_parser
//
/*!
 * @brief A factory function for a parser of a part of multipart message.
 *
 * Handles the following rule:
@verbatim
part := *( token ':' OWS field-value CR LF ) CR LF body
@endverbatim
 *
 * Produces parsed_part_t instance.
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline auto
make_parser()
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace impl */

//
// try_parse_part
//
/*!
 * @brief Helper function for parsing content of one part of a multipart body.
 *
 * This function is intended to be used with split_multipart_body():
 * @code
 * using namespace restinio::multipart_body;
 *
 * const auto boundary = detect_boundary_for_multipart_body(
 * 		req, "multipart", "form-data" );
 * if( boundary )
 * {
 * 	const auto parts = split_multipart_body( req.body(), *boundary );
 * 	for( restinio::string_view_t one_part : parts )
 * 	{
 * 		const auto parsed_part = try_parse_part( one_part );
 * 		if( parsed_part )
 * 		{
 * 			... // Handle the content of the parsed part.
 * 		}
 * 	}
 * }
 * @endcode
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline expected_t< parsed_part_t, restinio::easy_parser::parse_error_t >
try_parse_part( string_view_t part )
{ __builtin_trap() /* STUB: not implemented */; }

//
// handling_result_t
//
/*!
 * @brief The result to be returned from user-provided handler of
 * parts of multipart body.
 *
 * @since v.0.6.1
 */
enum class handling_result_t
{
	//! Enumeration of parts should be continued.
	//! If there is another part the user-provided handler will
	//! be called for it.
	continue_enumeration,
	//! Enumeration of parts should be stopped.
	//! All remaining parts of multipart body will be skipped.
	//! But the result of the enumeration will be successful.
	stop_enumeration,
	//! Enumeration of parts should be ignored.
	//! All remaining parts of multipart body will be skipped and
	//! the result of the enumeration will be a failure.
	terminate_enumeration
};

//
// enumeration_error_t
//
/*!
 * @brief The result of an attempt to enumerate parts of a multipart body.
 *
 * @since v.0.6.1
 */
enum class enumeration_error_t
{
	//! Content-Type field is not found.
	//! If Content-Type is absent there is no way to detect 'boundary'
	//! parameter.
	content_type_field_not_found,
	//! Unable to parse Content-Type field value.
	content_type_field_parse_error,
	//! Content-Type field value parsed but doesn't contain an appropriate
	//! value. For example there can be media-type different from 'multipart'
	//! or 'boundary' parameter can be absent.
	content_type_field_inappropriate_value,
	//! Value of 'boundary' parameter is invalid (for example it contains
	//! some illegal characters).
	illegal_boundary_value,
	//! No parts of a multipart body actually found.
	no_parts_found,
	//! Enumeration of parts was aborted by user-provided handler.
	//! This code is returned when user-provided handler returns
	//! handling_result_t::terminate_enumeration.
	terminated_by_handler,
	//! Some unexpected error encountered during the enumeration.
	unexpected_error
};

namespace impl
{

namespace boundary_value_checkers
{

// From https://tools.ietf.org/html/rfc1521:
//
// boundary := 0*69<bchars> bcharsnospace
//
// bchars := bcharsnospace / " "
//
// bcharsnospace :=  DIGIT / ALPHA / "'" / "(" / ")" / "+" /"_"
//                 / "," / "-" / "." / "/" / ":" / "=" / "?"
//
[[nodiscard]]
constexpr bool
is_bcharnospace( char ch )
{ return {}; }

[[nodiscard]]
constexpr bool
is_bchar( char ch )
{ return {}; }

} /* namespace boundary_value_checkers */

} /* namespace impl */

//
// check_boundary_value
//
/*!
 * @brief A helper function for checking the validity of 'boundary' value.
 *
 * The allowed format for 'boundary' value is defined here:
 * https://tools.ietf.org/html/rfc2046
@verbatim
     boundary := 0*69<bchars> bcharsnospace

     bchars := bcharsnospace / " "

     bcharsnospace := DIGIT / ALPHA / "'" / "(" / ")" /
                      "+" / "_" / "," / "-" / "." /
                      "/" / ":" / "=" / "?"
@endverbatim
 *
 * @return enumeration_error_t::illegal_boundary_value if @a value has
 * illegal value or an empty optional if there is no errros detected.
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline std::optional< enumeration_error_t >
check_boundary_value( string_view_t value )
{ __builtin_trap() /* STUB: not implemented */; }

//
// detect_boundary_for_multipart_body
//
/*!
 * @brief Helper function for parsing Content-Type field and extracting
 * the value of 'boundary' parameter.
 *
 * It finds Content-Type field, then parses it, then checks the value
 * of media-type, then finds 'boundary' parameter, the checks the validity
 * of 'boundary' value and then adds two leading hypens to the value of
 * 'boundary' parameter.
 *
 * The returned value (if there is no error) can be used for spliting
 * a multipart body to separate parts.
 *
 * @since v.0.6.1
 */
template< typename Extra_Data >
[[nodiscard]]
expected_t< std::string, enumeration_error_t >
detect_boundary_for_multipart_body(
	const generic_request_t< Extra_Data > & req,
	string_view_t expected_media_type,
	std::optional< string_view_t > expected_media_subtype )
{ __builtin_trap() /* STUB: not implemented */; }

namespace impl
{

/*!
 * @brief A function that parses every part of a multipart body and
 * calls a user-provided handler for every parsed part.
 *
 * @return the count of parts successfuly handled by @a handler or
 * error code in the case if some error is detected.
 *
 * @since v.0.6.1
 */
template< typename Handler >
[[nodiscard]]
expected_t< std::size_t, enumeration_error_t >
enumerate_parts_of_request_body(
	const std::vector< string_view_t > & parts,
	Handler && handler )
{ __builtin_trap() /* STUB: not implemented */; }

//
// valid_handler_type
//
template< typename, typename = restinio::utils::metaprogramming::void_t<> >
struct valid_handler_type : public std::false_type {};

template< typename T >
struct valid_handler_type<
		T,
		restinio::utils::metaprogramming::void_t<
			std::enable_if_t<
				std::is_same<
					handling_result_t,
					decltype(std::declval<T>()(std::declval<parsed_part_t>()))
				>::value,
				bool
			>
		>
	> : public std::true_type
{};

} /* namespace impl */

//
// enumerate_parts
//
/*!
 * @brief A helper function for enumeration of parts of a multipart body.
 *
 * This function:
 *
 * - finds Content-Type field for @a req;
 * - parses Content-Type field, checks the media-type and extracts
 *   the value of 'boundary' parameter. The extracted 'boundary'
 *   parameter is checked for validity;
 * - splits the body of @a req using value of 'boundary' parameter;
 * - enumerates every part of body, parses every part and calls
 *   @handler for every parsed part.
 *
 * Enumeration stops if @a handler returns handling_result_t::stop_enumeration
 * or handling_result_t::terminate_enumeration. If @a handler returns
 * handling_result_t::terminate_enumeration the enumerate_parts() returns
 * enumeration_error_t::terminated_by_handler error code.
 *
 * A handler passed as @a handler argument should be a function or
 * lambda/functor with one of the following formats:
 * @code
 * handling_result_t(parsed_part_t part);
 * handling_result_t(parsed_part_t && part);
 * handling_result_t(const parsed_part_t & part);
 * @endcode
 * Note that enumerate_part() passes parsed_part_t instance to
 * @a handler as rvalue reference. And this reference will be invalidaded
 * after the return from @a handler.
 *
 * Usage example:
 * @code
 * auto on_post(const restinio::request_handle_t & req) {
 * 	using namespace restinio::multipart_body;
 * 	const auto result = enumerate_parts( *req,
 * 		[](parsed_part_t part) {
 * 			... // Some actions with the current part.
 * 			return handling_result_t::continue_enumeration;
 * 		},
 * 		"multipart", "form-data" );
 * 	if(result) {
 * 		... // Producing positive response.
 * 	}
 * 	else {
 * 		... // Producing negative response.
 * 	}
 * 	return restinio::request_accepted();
 * }
 * @endcode
 *
 * @return the count of parts successfuly handled by @a handler or
 * error code in the case if some error is detected.
 *
 * @since v.0.6.1
 */
template< typename User_Type, typename Handler >
[[nodiscard]]
expected_t< std::size_t, enumeration_error_t >
enumerate_parts(
	//! The request to be handled.
	const generic_request_t< User_Type > & req,
	//! The handler to be called for every parsed part.
	Handler && handler,
	//! The expected value of 'type' part of 'media-type' from Content-Type.
	//! If 'type' part is not equal to @a expected_media_type then
	//! enumeration won't be performed.
	//!
	//! @note
	//! The special value '*' is not handled here.
	string_view_t expected_media_type = string_view_t{ "multipart" },
	//! The optional expected value of 'subtype' part of 'media-type'
	//! from Content-Type. If @a expected_media_subtype is specified and
	//! missmatch with 'subtype' part then enumeration won't be performed.
	//!
	//! @note
	//! The special value '*' is not handled here.
	std::optional< string_view_t > expected_media_subtype = std::nullopt )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace multipart_body */

} /* namespace restinio */

