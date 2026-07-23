/*
	restinio
*/

/*!
	Fixed size buffer.
*/

#pragma once

#include <vector>

#include <restinio/asio_include.hpp>

namespace restinio
{

namespace impl
{

//
// fixed_buffer_t
//

//! Helper class for reading bytes and feeding them to parser.
class fixed_buffer_t
{
	public:
		fixed_buffer_t( const fixed_buffer_t & ) = delete;
		fixed_buffer_t & operator = ( const fixed_buffer_t & ) = delete;
		fixed_buffer_t( fixed_buffer_t && ) = delete;
		fixed_buffer_t & operator = ( fixed_buffer_t && ) = delete;

		explicit fixed_buffer_t( std::size_t size )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Make asio buffer for reading bytes from socket.
		auto
		make_asio_buffer() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Mark how many bytes were obtained.
		void
		obtained_bytes( std::size_t length ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Mark how many bytes were obtained.
		void
		consumed_bytes( std::size_t length ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! How many unconsumed bytes are there in buffer.
		std::size_t length() const noexcept { __builtin_trap() /* STUB: not implemented */; }

		//! Get pointer to unconsumed bytes.
		/*!
			\note To check that buffer has unconsumed bytes use length().
		*/
		const char * bytes() const noexcept { __builtin_trap() /* STUB: not implemented */; }

	private:
		//! Buffer for io operation.
		std::vector< char > m_buf;

		//! unconsumed data left in buffer:
		//! \{
		//! Start of data in buffer.
		std::size_t m_ready_pos{0};

		//! Data size.
		std::size_t m_ready_length{0};
		//! \}
};

} /* namespace impl */

} /* namespace restinio */
