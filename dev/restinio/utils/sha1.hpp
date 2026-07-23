/*
	restinio
*/

/*!
	SHA1 implementation.
*/

#pragma once

#include <restinio/utils/impl/bitops.hpp>

#include <string>
#include <array>
#include <exception>
#include <iostream> // std::cout, debug
#include <algorithm>

namespace restinio
{

namespace utils
{

namespace sha1
{

// Block size in bytes.
constexpr std::uint8_t block_size = 64;

// Number of 32bit integers in block.
constexpr std::uint8_t block_ints = 16;

// Word size in digest in bytes.
constexpr std::uint8_t word_size = 4;

// Digest size in bytes.
constexpr std::uint8_t digest_size = 20;

// Number of words in digest.
constexpr std::size_t digest_array_size = digest_size / word_size ;

using byte_block_t = std::array< std::uint8_t, block_size >;
using int_block_t = std::array< std::uint32_t, block_ints >;
using digest_t = std::array< std::uint32_t, digest_array_size >;

template< class T >
inline std::uint8_t
as_uint8( T what )
{ __builtin_trap() /* STUB: not implemented */; }

template< class T >
inline std::uint32_t
as_uint32( T what )
{ __builtin_trap() /* STUB: not implemented */; }

template< class T >
const std::uint8_t *
as_uint8_ptr( const T * what )
{ __builtin_trap() /* STUB: not implemented */; }

template< unsigned int Shift >
std::uint32_t
rotate_left( const std::uint32_t x )
{ __builtin_trap() /* STUB: not implemented */; }

template< unsigned int Shift >
inline std::uint8_t
octet_from( std::uint32_t x )
{ __builtin_trap() /* STUB: not implemented */; }

static uint32_t blk(const int_block_t & block, const size_t i)
{ __builtin_trap() /* STUB: not implemented */; }

inline void
R0(const int_block_t & block, const uint32_t v, uint32_t &w, const uint32_t x, const uint32_t y, uint32_t &z, const size_t i)
{ __builtin_trap() /* STUB: not implemented */; }


inline void
R1(int_block_t & block, const uint32_t v, uint32_t &w, const uint32_t x, const uint32_t y, uint32_t &z, const size_t i)
{ __builtin_trap() /* STUB: not implemented */; }


inline void
R2(int_block_t & block, const uint32_t v, uint32_t &w, const uint32_t x, const uint32_t y, uint32_t &z, const size_t i)
{ __builtin_trap() /* STUB: not implemented */; }

inline void
R3(int_block_t & block, const uint32_t v, uint32_t &w, const uint32_t x, const uint32_t y, uint32_t &z, const size_t i)
{ __builtin_trap() /* STUB: not implemented */; }


inline void
R4(int_block_t & block, const uint32_t v, uint32_t &w, const uint32_t x, const uint32_t y, uint32_t &z, const size_t i)
{ __builtin_trap() /* STUB: not implemented */; }

inline void
transform( digest_t & digest, const byte_block_t & buf )
{ __builtin_trap() /* STUB: not implemented */; }

struct builder_t
{
	public:

		builder_t()
		{ __builtin_trap() /* STUB: not implemented */; }

		~builder_t()
		{ __builtin_trap() /* STUB: not implemented */; }

		inline builder_t &
		update( const std::uint8_t * what, std::size_t length )
		{ __builtin_trap() /* STUB: not implemented */; }

		digest_t
		finish()
		{ __builtin_trap() /* STUB: not implemented */; }

	private:

		std::uint_fast64_t
		calculate_total_bits_count() const
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		store_total_bits_to_buffer()
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		reset()
		{ __builtin_trap() /* STUB: not implemented */; }

		digest_t m_digest;

		size_t m_buffer_len;
		size_t m_transforms_count;

		byte_block_t m_buffer;
};

namespace details
{

template< unsigned int Shift >
unsigned int
halfbyte( digest_t::value_type v )
{ __builtin_trap() /* STUB: not implemented */; }

template< unsigned int Shift >
unsigned int
byte( digest_t::value_type v )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace details */

inline std::string
to_hex_string( const digest_t & what )
{ __builtin_trap() /* STUB: not implemented */; }

inline std::string
to_string( const digest_t & what )
{ __builtin_trap() /* STUB: not implemented */; }

inline digest_t
make_digest( const std::uint8_t * what, std::size_t length )
{ __builtin_trap() /* STUB: not implemented */; }

template< class T >
inline digest_t
make_digest( const T * begin, const T * end )
{ __builtin_trap() /* STUB: not implemented */; }

inline digest_t
make_digest( const char * what, std::size_t length )
{ __builtin_trap() /* STUB: not implemented */; }

inline digest_t
make_digest( string_view_t sv )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace sha1 */

} /* namespace utils */

} /* namespace restinio */
