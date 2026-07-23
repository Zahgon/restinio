/*
	restinio
*/

/*!
	HTTP-Server.
*/

#pragma once

#include <restinio/exception.hpp>
#include <restinio/settings.hpp>
#include <restinio/request_handler.hpp>
#include <restinio/impl/acceptor.hpp>
#include <restinio/traits.hpp>

#include <memory>

namespace restinio
{

//
// io_context_shared_ptr_t
//
using io_context_shared_ptr_t = std::shared_ptr< asio_ns::io_context >;

//
// io_context_holder_t
//
/*!
 * \brief Helper class for holding shared pointer to io_context.
 *
 * It intended to be used as argument to http_server_t's constructor.
 */
class io_context_holder_t
{
	io_context_shared_ptr_t m_context;
public :
	io_context_holder_t( io_context_shared_ptr_t context )
		: m_context( std::move(context) )
	{ __builtin_trap() /* STUB: not implemented */; }

	io_context_shared_ptr_t
	giveaway_context()
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// own_io_context
//
/*!
 * \brief Function which tells that http_server should create and use
 * its own instance of io_context.
 *
 * Usage example:
 * \code
 * restinio::http_server_t<> server(
 * 		restinio::own_io_context(),
 * 		restinio::server_settings_t<>()... );
 * \endcode
 */
inline io_context_holder_t
own_io_context()
{ __builtin_trap() /* STUB: not implemented */; }

//
// external_io_context
//
/*!
 * \brief Function which tells that http_server should use external
 * instance of io_context and should not controll its lifetime.
 *
 * Usage example:
 * \code
 * asio::io_context ctx;
 * ...
 * restinio::http_server_t<> server(
 * 		restinio::external_io_context(ctx),
 * 		restinio::server_settings_t<>()...);
 * \endcode
 */
inline io_context_holder_t
external_io_context( asio_ns::io_context & ctx )
{ __builtin_trap() /* STUB: not implemented */; }

//
// http_server_t
//

//! Class for http-server.
/*!
	With the help of this class one can run a server.
	Server can be started and stopped in sync or async way.

	Please note that it is responsibility of user to provide a working
	context for http_server. It means that user must call
	asio::io_context::run() on some work thread (or on several working
	threads).

	Sync way for starting and stopping a http_server can be used only if
	http_server_t::open_sync() and http_server_t::close_sync() methods
	are called somewhere inside asio::io_context::run(). For example:
	\code
	// Create and initialize object.
	restinio::http_server_t< my_traits_t > server{
			restinio::own_io_context(),
			[&]( auto & settings ){
				//
				settings
					.port( args.port() )
					// .set_more_params( ... )
					.request_handler(
						[]( restinio::request_handle_t req ){
								// Handle request.
						} );
			} };

	// Post initial action to asio event loop.
	asio::post( server.io_context(),
		[&] {
			// Starting the server in a sync way.
			server.open_sync();
		} );

	// Running server.
	server.io_context().run();
	\endcode

	Async way for starting and stopping a http_server can be used if
	http_server_t::open_async() and http_server_t::close_async() can be
	called from any other thread. For example:
	\code
	asio::io_context io_ctx;
	restinio::http_server_t< my_traits_t > server{
			restinio::external_io_context(io_ctx),
			[&]( auto & settings ) { ... } };

	// Launch thread on which server will work.
	std::thread server_thread{ [&] {
			io_ctx.run();
		} };

	// This variable will be used for holding information about
	// a possible exception in open_async.
	std::exception_ptr exception_from_open_async;

	// Start server in async way. Actual start will be performed
	// on the context of server_thread.
	server.open_async(
			// Ok callback. Nothing to do.
			[]() noexcept {},
			// Error callback. Just store information about an exception.
			[&]( std::exception_ptr ex_ptr ) noexcept {
				exception_from_open_async = ex_ptr;
			} );
	...
	// Wait while server_thread finishes its work.
	server_thread.join();
	\endcode
*/
template < typename Traits = default_traits_t >
class http_server_t
{
		using connection_settings_t = impl::connection_settings_t< Traits >;
		using connection_factory_t = impl::connection_factory_t< Traits >;
		using acceptor_t = impl::acceptor_t< Traits >;
		using timer_manager_t = typename Traits::timer_manager_t;
		using timer_manager_handle_t = std::shared_ptr< timer_manager_t >;

	public:
		/*!
		 * @brief An alias for Traits type.
		 *
		 * @since v.0.5.0
		 */
		using traits_t = Traits;

		// This is not Copyable nor Moveable type.
		http_server_t( const http_server_t & ) = delete;
		http_server_t( http_server_t && ) = delete;

		template<typename D>
		http_server_t(
			io_context_holder_t io_context,
			basic_server_settings_t< D, Traits > && settings )
			:	m_io_context{ io_context.giveaway_context() }
			,	m_cleanup_functor{ settings.giveaway_cleanup_func() }
		{ __builtin_trap() /* STUB: not implemented */; }

		template<
			typename Configurator,
			// Use SFINAE.
			// This constructor must be called only if Configurator
			// allows to call operator() with server_settings_t& arg.
			typename = decltype(
					std::declval<Configurator>()(
							std::declval<server_settings_t<Traits>&>() ) ) >
		http_server_t(
			io_context_holder_t io_context,
			Configurator && configurator )
			:	http_server_t{
					io_context,
					exec_configurator< Traits, Configurator >(
						std::forward< Configurator >( configurator ) ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		//! It is allowed to inherit from http_server_t
		virtual ~http_server_t()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get io_context on which server runs.
		asio_ns::io_context & io_context() noexcept { __builtin_trap() /* STUB: not implemented */; }

		//! Starts server in async way.
		/*!
			\note It is necessary to be sure that ioservice is running.

			\attention
			\a open_ok_cb and \a open_err_cb should be noexcept
			functions/lambdas. This requirement is not enforced by
			static_assert in RESTinio's code to avoid problems in
			cases when `std::function` is used for these callbacks.
		*/
		template <
				typename Server_Open_Ok_CB,
				typename Server_Open_Error_CB >
		void
		open_async(
			Server_Open_Ok_CB open_ok_cb,
			Server_Open_Error_CB open_err_cb )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Start server.
		/*!
			If server was started successfully then function returns,
			otherwise it throws.
		*/
		void
		open_sync()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Closes server in async way.
		/*!
		 * Usage example:
		 * \code
		 * restinio::http_server_t< my_traits > server{ ... };
		 *
		 * server.open_async(...);
		 *
		 * // It's time to close the server.
		 * server.close_async(
		 * 	// OK callback. Will be called if acceptor and other
		 * 	// stuff is closed without problems.
		 * 	// Please note that OK callback should not throw exceptions.
		 * 	[&]() noexcept {
		 * 		... // Some actions to perform if everything is OK.
		 * 		    // For example, shutting down worker threads.
		 * 	},
		 * 	// Error callback. Will be called if an exception is thrown
		 * 	// during closing acceptor or other stuff.
		 * 	// Please note that error callback should not throw exceptions.
		 * 	[]( std::exception_ptr ex ) noexcept {
		 * 		... // Some actions. Like storing `ex` somewhere.
		 * 	} );
		 * \endcode
		 *
		 * \attention
		 * If an error is thrown during closing the acceptor and other stuff,
		 * the \a close_err_cb is called, but the state of the http_server_t
		 * is undefined.
		 *
		 * \attention
		 * \a close_ok_cb and \a close_err_cb should be noexcept
		 * functions/lambdas. This requirement is not enforced by
		 * static_assert in RESTinio's code to avoid problems in
		 * cases when `std::function` is used for these callbacks.
		 */
		template <
				typename Server_Close_Ok_CB,
				typename Server_Close_Error_CB >
		void
		close_async(
			Server_Close_Ok_CB close_ok_cb,
			Server_Close_Error_CB close_err_cb )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Stop server.
		/*!
			If server was stopped successfully then function returns,
			otherwise it throws.
		*/
		void
		close_sync()
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		//! A wrapper for asio io_context where server is running.
		io_context_shared_ptr_t m_io_context;

		//! An optional user's cleanup functor.
		cleanup_functor_t m_cleanup_functor;

		//! Acceptor for new connections.
		std::shared_ptr< acceptor_t > m_acceptor;

		//! Timer manager object.
		timer_manager_handle_t m_timer_manager;

		//! State of server.
		enum class running_state_t
		{
			not_running,
			running,
		};

		//! Server state.
		running_state_t m_running_state{ running_state_t::not_running };

		//! Call a cleanup functor if it is defined.
		/*!
		 * \note
		 * Cleanup functor can be called only once. Next call to
		 * call_cleanup_functor() will do nothing.
		 *
		 * \attention
		 * Cleanup functor can't throw.
		 */
		void
		call_cleanup_functor() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Call callback and terminate the application if callback throws.
		template< typename Callback >
		static void call_nothrow_cb( Callback && cb ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace restinio */

