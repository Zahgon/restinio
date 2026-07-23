/*
	restinio
*/

/*!
	HTTP-Connection handler routine.
*/

#pragma once

#include <array>
#include <numeric>

#include <restinio/buffers.hpp>

namespace restinio
{

namespace impl
{

//
// ct_string_len
//

//! Compile time c-string length.
template< std::size_t N >
inline constexpr std::size_t ct_string_len( const char (&)[N] ) noexcept
{ return {}; }

enum class content_length_field_presence_t : std::uint8_t
{
	add_content_length,
	skip_content_length
};

//
// calculate_approx_buffer_size_for_header()
//

//! Calculate buffer size that is enough for serializing the buffer.
inline std::size_t
calculate_approx_buffer_size_for_header(
	const http_response_header_t & h ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

//
// create_header_string()
//

//! Creates a string for http response header.
inline std::string
create_header_string(
	const http_response_header_t & h,
	content_length_field_presence_t content_length_field_presence =
		content_length_field_presence_t::add_content_length,
	std::size_t buffer_size = 0 )
{ __builtin_trap() /* STUB: not implemented */; }

inline auto
create_not_implemented_resp()
{ __builtin_trap() /* STUB: not implemented */; }

inline auto
create_timeout_resp()
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace impl */

} /* namespace restinio */
