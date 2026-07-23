/*
	restinio
*/

/*!
	Convert strings to numeric types.
*/

#pragma once

#include <cctype>
#include <string>
#include <limits>
#include <stdexcept>
#include <algorithm>

#include <restinio/impl/include_fmtlib.hpp>

#include <restinio/string_view.hpp>
#include <restinio/exception.hpp>

#include "from_string_details.ipp"

namespace restinio
{

namespace utils
{

//! Read int values.
//! \{

inline void
read_value( std::int64_t & v, const char * data, std::size_t size )
{ __builtin_trap() /* STUB: not implemented */; }

inline void
read_value( std::uint64_t & v, const char * data, std::size_t size )
{ __builtin_trap() /* STUB: not implemented */; }

inline void
read_value( std::int32_t & v, const char * data, std::size_t size )
{ __builtin_trap() /* STUB: not implemented */; }

inline void
read_value( std::uint32_t & v, const char * data, std::size_t size )
{ __builtin_trap() /* STUB: not implemented */; }

inline void
read_value( std::int16_t & v, const char * data, std::size_t size )
{ __builtin_trap() /* STUB: not implemented */; }

inline void
read_value( std::uint16_t & v, const char * data, std::size_t size )
{ __builtin_trap() /* STUB: not implemented */; }

inline void
read_value( std::int8_t & v, const char * data, std::size_t size )
{ __builtin_trap() /* STUB: not implemented */; }

inline void
read_value( std::uint8_t & v, const char * data, std::size_t size )
{ __builtin_trap() /* STUB: not implemented */; }
//! \}


//! Read float values.
//! \{
inline void
read_value( float & v, const char * data, std::size_t size )
{ __builtin_trap() /* STUB: not implemented */; }

inline void
read_value( double & v, const char * data, std::size_t size )
{ __builtin_trap() /* STUB: not implemented */; }
//! \}

//! Get a value from string.
template < typename Value_Type >
Value_Type
from_string( string_view_t s )
{ __builtin_trap() /* STUB: not implemented */; }

//! Get a value from string.
template <>
inline std::string
from_string< std::string >( string_view_t s )
{ __builtin_trap() /* STUB: not implemented */; }

//! Get a value from string_view.
template <>
inline string_view_t
from_string< string_view_t >( string_view_t s )
{ __builtin_trap() /* STUB: not implemented */; }

// //! Get a value from string.
// template < typename Value_Type >
// Value_Type
// from_string( const std::string & s )
// {
// 	return from_string< Value_Type >( string_view_t{ s.data(), s.size() } );
// }

} /* namespace utils */

} /* namespace restinio */
