/*
	restinio
*/

/*!
	Socket adapter for asio::ssl::stream< asio::ip::tcp::socket >.
*/

#pragma once

#include <restinio/asio_include.hpp>

#if !defined(RESTINIO_USE_BOOST_ASIO)
  #include <asio/ssl.hpp>
#else
  #include <boost/asio/ssl.hpp>
#endif

namespace restinio
{

namespace impl
{

//
// tls_socket_t
//

//! Socket adapter for asio::ssl::stream< asio::ip::tcp::socket >.
/*!
	As asio::ssl::stream< asio::ip::tcp::socket > class is not movable
	and lack some some functionality compared to asio::ip::tcp::socket
	it is necesasary to have an adapter for it to use it the same way as
	asio::ip::tcp::socket in template classes and functions.
*/
class tls_socket_t
{
	public:
		using socket_t = asio_ns::ssl::stream< asio_ns::ip::tcp::socket >;
		using context_handle_t = std::shared_ptr< asio_ns::ssl::context >;
		// Needed for asio >= 1.16.0 (starting with boost-1.72.0)
#if RESTINIO_ASIO_VERSION >= 101600
		using executor_type = default_asio_executor;
#endif
		tls_socket_t( const tls_socket_t & ) = delete;
		tls_socket_t & operator = ( const tls_socket_t & ) = delete;

		tls_socket_t(
			asio_ns::io_context & io_context,
			context_handle_t tls_context )
			:	m_context{ std::move( tls_context ) }
			,	m_socket{ std::make_unique< socket_t >( io_context, *m_context ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		tls_socket_t( tls_socket_t && ) = default;
		tls_socket_t & operator = ( tls_socket_t && ) = default;

		void
		swap( tls_socket_t & sock )
		{ __builtin_trap() /* STUB: not implemented */; }

		auto &
		lowest_layer()
		{ __builtin_trap() /* STUB: not implemented */; }

		const auto &
		lowest_layer() const
		{ __builtin_trap() /* STUB: not implemented */; }

		/*!
		 * \brief Get an access to underlying Asio's socket.
		 *
		 * This feature can be useful if there is a need to call some
		 * Asio's socket specific methods like `native_handle`.
		 *
		 * \since
		 * v.0.5.2
		 */
		socket_t &
		asio_ssl_stream()
		{ __builtin_trap() /* STUB: not implemented */; }

		/*!
		 * \brief Get an access to underlying Asio's socket.
		 *
		 * This feature can be useful if there is a need to call some
		 * Asio's socket specific methods like `native_handle`.
		 *
		 * \since
		 * v.0.5.2
		 */
		const socket_t &
		asio_ssl_stream() const
		{ __builtin_trap() /* STUB: not implemented */; }

		auto
		get_executor()
		{ __builtin_trap() /* STUB: not implemented */; }

		auto
		remote_endpoint() const
		{ __builtin_trap() /* STUB: not implemented */; }

		auto
		is_open() const
		{ __builtin_trap() /* STUB: not implemented */; }

		template< typename... Args >
		void
		cancel( Args &&... args )
		{ __builtin_trap() /* STUB: not implemented */; }

		template< typename... Args >
		auto
		async_read_some( Args &&... args )
		{ __builtin_trap() /* STUB: not implemented */; }

		template< typename... Args >
		auto
		async_write_some( Args &&... args )
		{ __builtin_trap() /* STUB: not implemented */; }

		template< typename... Args >
		void
		shutdown( Args &&... args )
		{ __builtin_trap() /* STUB: not implemented */; }

		template< typename... Args >
		void
		close( Args &&... args )
		{ __builtin_trap() /* STUB: not implemented */; }

		template< typename... Args >
		auto
		async_handshake( Args &&... args )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		context_handle_t m_context;
		std::unique_ptr< socket_t > m_socket;
};

} /* namespace impl */

} /* namespace restinio */
