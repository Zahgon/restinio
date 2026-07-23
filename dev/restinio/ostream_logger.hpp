/*
	restinio
*/

/*!
	Ready to use logger implementation for using with std::ostream.
*/

#pragma once

#include <restinio/null_mutex.hpp>

#include <restinio/impl/include_fmtlib.hpp>

#include <string>
#include <iostream>
#include <chrono>
#include <mutex>

namespace restinio
{

//
// ostream_logger_t
//

//! Logger for std::ostream.
/*!
	\note It is not efficient.
*/
template < typename Lock >
class ostream_logger_t
{
	public:
		ostream_logger_t( const ostream_logger_t & ) = delete;
		ostream_logger_t & operator = ( const ostream_logger_t & ) = delete;

		ostream_logger_t() noexcept
			:	m_out{ &std::cout }
		{ __builtin_trap() /* STUB: not implemented */; }

		ostream_logger_t( std::ostream & out ) noexcept
			:	m_out{ &out }
		{ __builtin_trap() /* STUB: not implemented */; }

		template< typename Message_Builder >
		void
		trace( Message_Builder && msg_builder )
		{ __builtin_trap() /* STUB: not implemented */; }

		template< typename Message_Builder >
		void
		info( Message_Builder && msg_builder )
		{ __builtin_trap() /* STUB: not implemented */; }

		template< typename Message_Builder >
		void
		warn( Message_Builder && msg_builder )
		{ __builtin_trap() /* STUB: not implemented */; }

		template< typename Message_Builder >
		void
		error( Message_Builder && msg_builder )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		void
		log_message( const char * tag, const std::string & msg )
		{ __builtin_trap() /* STUB: not implemented */; }

		Lock m_lock;
		std::ostream * m_out;
};

using single_threaded_ostream_logger_t = ostream_logger_t< null_mutex_t >;
using shared_ostream_logger_t = ostream_logger_t< std::mutex >;

} /* namespace restinio */
