/*
	restinio
*/

/*!
	Base64 implementation.
*/

#pragma once

#include <restinio/exception.hpp>
#include <restinio/expected.hpp>

#include <restinio/utils/impl/bitops.hpp>

#include <restinio/impl/include_fmtlib.hpp>

#include <string>
#include <array>
#include <exception>
#include <iostream> // std::cout, debug

namespace restinio
{

namespace utils
{

namespace base64
{

#include "base64_lut.ipp"

using uint_type_t = std::uint_fast32_t;

inline bool
is_base64_char( char c ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

inline bool
is_valid_base64_string( string_view_t str ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

inline uint_type_t
uch( char ch )
{ __builtin_trap() /* STUB: not implemented */; }

template<unsigned int Shift>
char
sixbits_char( uint_type_t bs )
{ __builtin_trap() /* STUB: not implemented */; }

inline std::string
encode( string_view_t str )
{ __builtin_trap() /* STUB: not implemented */; }

//! Description of base64 decode error.
enum class decoding_error_t
{
	invalid_base64_sequence
};

inline expected_t< std::string, decoding_error_t >
try_decode( string_view_t str )
{ __builtin_trap() /* STUB: not implemented */; }

namespace impl
{

inline void
throw_exception_on_invalid_base64_string( string_view_t str )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace impl */

inline std::string
decode( string_view_t str )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace base64 */

} /* namespace utils */

} /* namespace restinio */

