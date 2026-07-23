/*
	restinio
*/

/*!
	HTTP-connection routine.
*/

#pragma once

#include <restinio/asio_include.hpp>

#include <llhttp.h>

#include <restinio/impl/include_fmtlib.hpp>

#include <restinio/exception.hpp>
#include <restinio/http_headers.hpp>
#include <restinio/request_handler.hpp>
#include <restinio/connection_count_limiter.hpp>
#include <restinio/impl/connection_base.hpp>
#include <restinio/impl/header_helpers.hpp>
#include <restinio/impl/response_coordinator.hpp>
#include <restinio/impl/connection_settings.hpp>
#include <restinio/impl/fixed_buffer.hpp>
#include <restinio/impl/write_group_output_ctx.hpp>
#include <restinio/impl/executor_wrapper.hpp>
#include <restinio/impl/sendfile_operation.hpp>

#include <restinio/utils/impl/safe_uint_truncate.hpp>
#include <restinio/utils/at_scope_exit.hpp>

namespace restinio
{

namespace impl
{

//
// http_parser_ctx_t
//

//! Parsing result context for using in parser callbacks.
/*!
	All data is used as temps, and is usable only
	after parsing completes new requests then it is moved out.
*/
struct http_parser_ctx_t
{
	//! Request data.
	//! \{
	http_request_header_t m_header;
	std::string m_body;
	//! \}

	//! Parser context temp values and flags.
	//! \{
	std::string m_current_field_name;
	std::size_t m_last_value_total_size{ 0u };

	/*!
	 * @since v.0.6.9
	 */
	bool m_leading_headers_completed{ false };

	/*!
	 * @since v.0.6.9
	 */
	chunked_input_info_block_t m_chunked_info_block;

	/*!
	 * @brief Chunk extnsion's params if any.
	 *
	 * @since v.0.7.0
	 */
	chunk_ext_params_unique_ptr_t m_chunk_ext_params;

	/*!
	 * @brief How many bytes were parsed for current request.
	 *
	 * @since v.0.7.0
	 */
	std::size_t m_bytes_parsed;

	//! \}

	//! Flag: is http message parsed completely.
	bool m_message_complete{ false };

	/*!
	 * @brief Total number of parsed HTTP-fields.
	 *
	 * This number includes the number of leading HTTP-fields and the number
	 * of trailing HTTP-fields (in the case of chunked encoding).
	 *
	 * @since v.0.6.12
	 */
	std::size_t m_total_field_count{ 0u };

	/*!
	 * @brief Limits for the incoming message.
	 *
	 * @since v.0.6.12
	 */
	const incoming_http_msg_limits_t m_limits;

	/*!
	 * @brief The main constructor.
	 *
	 * @since v.0.6.12
	 */
	http_parser_ctx_t(
		incoming_http_msg_limits_t limits )
		:	m_limits{ limits }
	{ __builtin_trap() /* STUB: not implemented */; }

	//! Prepare context to handle new request.
	void
	reset()
	{ __builtin_trap() /* STUB: not implemented */; }

	//! Creates an instance of chunked_input_info if there is an info
	//! about chunks in the body.
	/*!
	 * @since v.0.6.9
	 */
	[[nodiscard]]
	chunked_input_info_unique_ptr_t
	make_chunked_input_info_if_necessary()
	{ __builtin_trap() /* STUB: not implemented */; }
};

//! Include parser callbacks.
#include "parser_callbacks.ipp"

//
// create_parser_settings()
//

//! Helper for setting parser settings.
/*!
	Is used to initialize const value in connection_settings_t ctor.
*/
template< typename Http_Methods >
inline llhttp_settings_t
create_parser_settings() noexcept
{ __builtin_trap() /* STUB: not implemented */; }

//
// connection_upgrade_stage_t
//

//! Enum for a flag specifying that connection is going to upgrade or not.
enum class connection_upgrade_stage_t : std::uint8_t
{
	//! No connection request in progress
	none,
	//! Request with connection-upgrade header came and waits for
	//! request handler to be called in non pipelined fashion
	//! (it must be the only request that is handled at the moment).
	pending_upgrade_handling,
	//! Handler for request with connection-upgrade header was called
	//! so any response data comming is for that request.
	//! If connection transforms to websocket connection
	//! then no further operations are expected.
	wait_for_upgrade_handling_result_or_nothing
};

//
// connection_input_t
//

//! Data associated with connection read routine.
struct connection_input_t
{
	connection_input_t(
		std::size_t buffer_size,
		incoming_http_msg_limits_t limits,
		const llhttp_settings_t* settings )
		:	m_parser_ctx{ limits }
		,	m_buf{ buffer_size }
	{ __builtin_trap() /* STUB: not implemented */; }

	//! HTTP-parser.
	//! \{
	llhttp_t m_parser;
	http_parser_ctx_t m_parser_ctx;
	//! \}

	//! Input buffer.
	fixed_buffer_t m_buf;

	//! Connection upgrade request stage.
	connection_upgrade_stage_t m_connection_upgrade_stage{
		connection_upgrade_stage_t::none };

	//! Flag to track whether read operation is performed now.
	bool m_read_operation_is_running{ false };

	//! Prepare parser for reading new http-message.
	void
	reset_parser()
	{ __builtin_trap() /* STUB: not implemented */; }
};

template < typename Connection, typename Start_Read_CB, typename Failed_CB >
void
prepare_connection_and_start_read(
	asio_ns::ip::tcp::socket & ,
	Connection & ,
	Start_Read_CB start_read_cb,
	Failed_CB )
{ __builtin_trap() /* STUB: not implemented */; }

// An overload for the case of non-TLS-connection.
inline tls_socket_t *
make_tls_socket_pointer_for_state_listener(
	asio_ns::ip::tcp::socket & ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

//
// connection_t
//

//! Context for handling http connections.
/*
	Working circle consists of the following steps:
	* wait for request -- reading from socket and parsing header and body;
	* handling request -- once the request is completely obtained it's handling
	is deligated to a handler chosen by handler factory;
	* writing response -- writing response to socket;
	* back to first step o close connection -- depending on keep-alive property
	of the last response the connection goes back to first step or
	shutdowns.

	Each step is controlled by timer (\see schedule_operation_timeout_callback())

	In case of errors connection closes itself.
*/
template < typename Traits >
class connection_t final
	:	public connection_base_t
	,	public executor_wrapper_t< typename Traits::strand_t >
{
		using executor_wrapper_base_t = executor_wrapper_t< typename Traits::strand_t >;

	public:
		using timer_manager_t = typename Traits::timer_manager_t;
		using timer_guard_t = typename timer_manager_t::timer_guard_t;
		using request_handler_t = request_handler_type_from_traits_t< Traits >;
		using generic_request_t = generic_request_type_from_traits_t< Traits >;
		using logger_t = typename Traits::logger_t;
		using strand_t = typename Traits::strand_t;
		using stream_socket_t = typename Traits::stream_socket_t;
		using lifetime_monitor_t =
				typename connection_count_limit_types<Traits>::lifetime_monitor_t;

		connection_t(
			//! Connection id.
			connection_id_t conn_id,
			//! Connection socket.
			stream_socket_t && socket,
			//! Settings that are common for connections.
			connection_settings_handle_t< Traits > settings,
			//! Remote endpoint for that connection.
			endpoint_t remote_endpoint,
			//! Lifetime monitor to be used for handling connection count.
			lifetime_monitor_t lifetime_monitor )
			:	connection_base_t{ conn_id }
			,	executor_wrapper_base_t{ socket.get_executor() }
			,	m_socket{ std::move( socket ) }
			,	m_settings{ std::move( settings ) }
			,	m_remote_endpoint{ std::move( remote_endpoint ) }
			,	m_input{
					m_settings->m_buffer_size,
					m_settings->m_incoming_http_msg_limits,
					&m_settings->m_parser_settings
				}
			,	m_response_coordinator{ m_settings->m_max_pipelined_requests }
			,	m_timer_guard{ m_settings->create_timer_guard() }
			,	m_request_handler{ *( m_settings->m_request_handler ) }
			,	m_logger{ *( m_settings->m_logger ) }
			,	m_lifetime_monitor{ std::move(lifetime_monitor) }
		{ __builtin_trap() /* STUB: not implemented */; }

		// Disable copy/move.
		connection_t( const connection_t & ) = delete;
		connection_t( connection_t && ) = delete;
		connection_t & operator = ( const connection_t & ) = delete;
		connection_t & operator = ( connection_t && ) = delete;

		~connection_t() override
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		init()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Start reading next htttp-message.
		void
		wait_for_http_message()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Internals that are necessary for upgrade.
		struct upgrade_internals_t
		{
			upgrade_internals_t(
				upgrade_internals_t && ) = default;

			upgrade_internals_t(
				connection_settings_handle_t< Traits > settings,
				stream_socket_t socket,
				lifetime_monitor_t lifetime_monitor )
				:	m_settings{ std::move(settings) }
				,	m_socket{ std::move( socket ) }
				,	m_lifetime_monitor{ std::move(lifetime_monitor) }
			{ __builtin_trap() /* STUB: not implemented */; }

			connection_settings_handle_t< Traits > m_settings;
			stream_socket_t m_socket;
			lifetime_monitor_t m_lifetime_monitor;
		};

		//! Move socket out of connection.
		upgrade_internals_t
		move_upgrade_internals()
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		//! Start (continue) a chain of read-parse-read-... operations.
		inline void
		consume_message()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle read operation result.
		inline void
		after_read( const asio_ns::error_code & ec, std::size_t length ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Parse some data.
		void
		consume_data( const char * data, std::size_t length )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle a given request message.
		void
		on_request_message_complete()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Calls handler for upgrade request.
		/*!
			Request data must be in input context (m_input).
		*/
		void
		handle_upgrade_request()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Write parts for specified request.
		virtual void
		write_response_parts(
			//! Request id.
			request_id_t request_id,
			//! Resp output flag.
			response_output_flags_t response_output_flags,
			//! Part of the response data.
			write_group_t wg ) override
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Write parts for specified request.
		void
		write_response_parts_impl(
			//! Request id.
			request_id_t request_id,
			//! Resp output flag.
			response_output_flags_t response_output_flags,
			//! Part of the response data.
			write_group_t wg )
		{ __builtin_trap() /* STUB: not implemented */; }

		// Check if there is something to write,
		// and if so starts write operation.
		void
		init_write_if_necessary()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Initiate write operation.
		void
		init_write()
		{ __builtin_trap() /* STUB: not implemented */; }

		// Use aliases for shorter names.
		using none_write_operation_t = write_group_output_ctx_t::none_write_operation_t;
		using trivial_write_operation_t = write_group_output_ctx_t::trivial_write_operation_t;
		using file_write_operation_t = write_group_output_ctx_t::file_write_operation_t;

		//! Start/continue/continue handling output data of current write group.
		/*!
			This function is a starting point of a loop process of sending data
			from a given write group.
			It extracts the next bunch of trivial buffers or a
			sendfile-runner and starts an appropriate write operation.
			In data of a given write group finishes,
			finish_handling_current_write_ctx() is invoked thus breaking the loop.

			@note
			Since v.0.6.0 this method is noexcept.
		*/
		void
		handle_current_write_ctx() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Run trivial buffers write operation.
		void
		handle_trivial_write_operation( const trivial_write_operation_t & op )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Run sendfile write operation.
		void
		handle_file_write_operation( file_write_operation_t & op )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Do post write actions for current write group.
		void
		finish_handling_current_write_ctx()
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		handle_nothing_to_write()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle write response finished.
		/*!
		 * @note
		 * Since v.0.6.0 this method is noexcept.
		 */
		void
		after_write( const asio_ns::error_code & ec ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Close connection functions.
		//! \{

		//! Standard close routine.
		void
		close() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Trigger an error.
		/*!
			Closes the connection and write to log
			an error message.
		*/
		template< typename Message_Builder >
		void
		trigger_error_and_close( Message_Builder msg_builder ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }
		//! \}

		//! Connection.
		stream_socket_t m_socket;

		//! Common paramaters of a connection.
		connection_settings_handle_t< Traits > m_settings;

		//! Remote endpoint for this connection.
		const endpoint_t m_remote_endpoint;

		//! Input routine.
		connection_input_t m_input;

		//! Write to socket operation context.
		write_group_output_ctx_t m_write_output_ctx;

		// Memo flag: whether we need to resume read after this group is written
		bool m_init_read_after_this_write{ false };

		//! Response coordinator.
		response_coordinator_t m_response_coordinator;

		//! Timer to controll operations.
		//! \{

		//! Check timeouts for all activities.
		static connection_t &
		cast_to_self( tcp_connection_ctx_base_t & base )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Schedules real timedout operations check on
		//! the executer of a connection.
		virtual void
		check_timeout( tcp_connection_ctx_handle_t & self ) override
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Callback type for timedout operations.
		using timout_cb_t = void (connection_t::* )( void );

		//! Callback to all if timeout happened.
		timout_cb_t m_current_timeout_cb{ nullptr };

		//! Timeout point of a current guarded operation.
		std::chrono::steady_clock::time_point m_current_timeout_after;
		//! Timer guard.
		timer_guard_t m_timer_guard;
		//! A prepared weak handle for passing it to timer guard.
		tcp_connection_ctx_weak_handle_t m_prepared_weak_ctx;

		//! Check timed out operation.
		void
		check_timeout_impl()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Schedule next timeout checking.
		void
		init_next_timeout_checking()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Stop timout guarding.
		void
		cancel_timeout_checking() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Helper function to work with timer guard.
		void
		schedule_operation_timeout_callback(
			std::chrono::steady_clock::time_point timeout_after,
			timout_cb_t timout_cb )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		schedule_operation_timeout_callback(
			std::chrono::steady_clock::duration timeout,
			timout_cb_t timout_cb )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		handle_xxx_timeout( const char * operation_name )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		handle_read_timeout()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Statr guard read operation if necessary.
		void
		guard_read_operation()
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		handle_request_handling_timeout()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Start guard request handling operation if necessary.
		void
		guard_request_handling_operation()
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		handle_write_response_timeout()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Start guard write operation if necessary.
		void
		guard_write_operation()
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		handle_sendfile_timeout()
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		guard_sendfile_operation( std::chrono::steady_clock::duration timelimit )
		{ __builtin_trap() /* STUB: not implemented */; }
		//! \}

		//! Request handler.
		request_handler_t & m_request_handler;

		//! Logger for operation
		logger_t & m_logger;

		/*!
		 * @brief Monitor of the connection lifetime.
		 *
		 * It's required for controlling the count of active parallel
		 * connections.
		 *
		 * @since v.0.6.12
		 */
		lifetime_monitor_t m_lifetime_monitor;
};

//
// connection_factory_t
//

//! Factory for connections.
template < typename Traits >
class connection_factory_t
{
	public:
		using logger_t = typename Traits::logger_t;
		using stream_socket_t = typename Traits::stream_socket_t;
		using lifetime_monitor_t =
			typename connection_count_limit_types<Traits>::lifetime_monitor_t;

		connection_factory_t(
			connection_settings_handle_t< Traits > connection_settings,
			std::unique_ptr< socket_options_setter_t > socket_options_setter )
			:	m_connection_settings{ std::move( connection_settings ) }
			,	m_socket_options_setter{ std::move( socket_options_setter ) }
			,	m_logger{ *(m_connection_settings->m_logger ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		// NOTE: since v.0.6.3 it returns non-empty
		// shared_ptr<connection_t<Traits>> or an exception is thrown in
		// the case of an error.
		// NOTE: since v.0.6.12 it accepts yet another parameter: lifetime_monitor.
		auto
		create_new_connection(
			stream_socket_t socket,
			endpoint_t remote_endpoint,
			lifetime_monitor_t lifetime_monitor )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		connection_id_t m_connection_id_counter{ 1 };

		connection_settings_handle_t< Traits > m_connection_settings;

		std::unique_ptr< socket_options_setter_t > m_socket_options_setter;

		logger_t & m_logger;
};

} /* namespace impl */

} /* namespace restinio */
