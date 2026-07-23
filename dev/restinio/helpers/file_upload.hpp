/*
 * RESTinio
 */

/*!
 * @file
 * @brief Various tools for simplification of file uploading.
 *
 * @since v.0.6.1
 */

#pragma once

#include <restinio/helpers/http_field_parsers/content-type.hpp>
#include <restinio/helpers/http_field_parsers/content-disposition.hpp>
#include <restinio/helpers/multipart_body.hpp>

#include <restinio/http_headers.hpp>
#include <restinio/request_handler.hpp>
#include <restinio/expected.hpp>

#include <iostream>

namespace restinio
{

namespace file_upload
{

//
// enumeration_error_t
//
/*!
 * @brief The result of an attempt to enumerate parts of a multipart body
 * that contains uploaded file.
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
	//! Unable to parse Content-Disposition field.
	content_disposition_field_parse_error,
	//! Content-Disposition field value parsed but doesn't contain an
	//! appropriate value. For example, there is no 'name' parameter.
	content_disposition_field_inappropriate_value,
	//! No parts of a multipart body actually found.
	no_parts_found,
	//! No files found in the current part.
	//! For example, there is no Content-Disposition field for that part,
	//! or Content-Disposition hasn't 'filename' and 'filename*'
	//! parameters.
	no_files_found,
	//! Enumeration of parts was aborted by user-provided handler.
	//! This code is returned when user-provided handler returns
	//! handling_result_t::terminate_enumeration.
	terminated_by_handler,
	//! Some unexpected error encountered during the enumeration.
	unexpected_error
};

namespace impl
{

/*!
 * @brief Helper function for conversion from one enumeration_error
 * to another.
 *
 * @since v.0.6.1
 */
[[nodiscard]]
constexpr enumeration_error_t
translate_enumeration_error(
	restinio::multipart_body::enumeration_error_t original )
{ return {}; }

} /* namespace impl */

//
// handling_result_t
//
/*!
 * @brief The result to be returned from user-provided handler of
 * parts of multipart body.
 *
 * @since v.0.6.1
 */
using handling_result_t = restinio::multipart_body::handling_result_t;

//
// part_description_t
//
/*!
 * @brief A description of one part with an uploaded file.
 *
 * @note
 * Values of @a filename_star and @a filename are optional.
 * But at least one of them won't be empty.
 * Both of them can be non-empty.
 *
 * @since v.0.6.1
 */
struct part_description_t
{
	//! HTTP-fields local for that part.
	/*!
	 * @note
	 * It can be empty if no HTTP-fields are found for that part.
	 */
	http_header_fields_t fields;
	//! The body of that part.
	string_view_t body;
	//! The value of Content-Disposition's 'name' parameter.
	std::string name;
	//! The value of Content-Disposition's 'filename*' parameter.
	/*!
	 * This field has the value only of 'filename*' parameter was
	 * found in Content-Disposition field.
	 *
	 * @attention
	 * If that field is presend then it is the original value extracted
	 * from Content-Disposition without any transformation. It means
	 * that this field will hold values defined in RFC5987 like:
	 * `utf-8'en-US'A%20some%20filename.txt`
	 */
	std::optional< std::string > filename_star;
	//! The value of Content-Disposition's 'filename' parameter.
	/*!
	 * This field has the value only of 'filename' parameter was
	 * found in Content-Disposition field.
	 */
	std::optional< std::string > filename;
};

//
// analyze_part
//
/*!
 * @brief Helper function for analyzing an already parsed part of
 * a multipart body for presence of an uploaded file.
 *
 * This function returns an instance of part_description_t if an
 * uploaded file is found in @a parsed_part.
 *
 * If an uploaded file isn't found or any error detected during analysis
 * of @a parsed_part then enumeration_error_t returned.
 *
 * Usage example:
 * @code
 * auto on_post(const restinio::request_handle_t & req) {
 * 	using namespace restinio::multipart_body;
 * 	using namespace restinio::file_upload;
 *
 * 	const auto result = enumerate_parts( *req,
 * 		[](parsed_part_t part) {
 * 			// Try to find an uploaded file in that part.
 * 			const auto uploaded_file = analyze_part(part);
 * 			if(uploaded_file) {
 * 				... // Some handling of the file content.
 * 			}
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
 * @since v.0.6.1
 */
[[nodiscard]]
inline expected_t< part_description_t, enumeration_error_t >
analyze_part( restinio::multipart_body::parsed_part_t parsed_part )
{ __builtin_trap() /* STUB: not implemented */; }

namespace impl
{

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
					decltype(std::declval<T>()(std::declval<part_description_t>()))
				>::value,
				bool
			>
		>
	> : public std::true_type
{};

} /* namespace impl */

/*!
 * @brief A helper function for enumeration of parts of a multipart body
 * those contain uploaded files.
 *
 * This function:
 *
 * - finds Content-Type field for @a req;
 * - parses Content-Type field, checks the media-type and extracts
 *   the value of 'boundary' parameter. The extracted 'boundary'
 *   parameter is checked for validity;
 * - splits the body of @a req using value of 'boundary' parameter;
 * - enumerates every part of body, parses every part and tries to
 *   find a Content-Disposition field with appropriate 'name' and
 *   'filename*'/'filename' parameters;
 * - if a part with appropriate Content-Disposition is found the
 *   @a handler is called for it.
 *
 * Enumeration stops if @a handler returns handling_result_t::stop_enumeration
 * or handling_result_t::terminate_enumeration. If @a handler returns
 * handling_result_t::terminate_enumeration the enumerate_parts() returns
 * enumeration_error_t::terminated_by_handler error code.
 *
 * A handler passed as @a handler argument should be a function or
 * lambda/functor with one of the following formats:
 * @code
 * handling_result_t(part_description_t part);
 * handling_result_t(part_description_t && part);
 * handling_result_t(const part_description_t & part);
 * @endcode
 * Note that enumerate_parts_with_files() passes part_description_t instance to
 * @a handler as rvalue reference. And this reference will be invalidaded after
 * the return from @a handler.
 *
 * Usage example:
 * @code
 * auto on_post(const restinio::request_handle_t & req) {
 * 	using namespace restinio::file_upload;
 *
 * 	const auto result = enumerate_parts_with_files( *req,
 * 		[](part_description_t part) {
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
 * @return the count of parts passed to @a handler or
 * error code in the case if some error is detected.
 *
 * @since v.0.6.1
 */
template< typename Extra_Data, typename Handler >
expected_t< std::size_t, enumeration_error_t >
enumerate_parts_with_files(
	//! Request to be processed.
	const generic_request_t< Extra_Data > & req,
	//! Handler to be called for every part with uploaded file.
	Handler && handler,
	//! The value of 'type' part of media-type in Content-Type field.
	//! Please note: the special value '*' is not supported here.
	string_view_t expected_media_type = string_view_t{"multipart"},
	//! The value of 'subtype' part of media-type in Content-Type field.
	string_view_t expected_media_subtype = string_view_t{"form-data"} )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace file_upload */

} /* namespace restinio */

