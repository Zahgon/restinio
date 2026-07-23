/*
	restinio
*/

/*!
	WebSocket connection routine.
*/

#pragma once

#include <queue>

#include <restinio/asio_include.hpp>

#include <llhttp.h>

#include <restinio/impl/include_fmtlib.hpp>

#include <restinio/core.hpp>
#include <restinio/impl/executor_wrapper.hpp>
#include <restinio/impl/write_group_output_ctx.hpp>
#include <restinio/websocket/message.hpp>
#include <restinio/websocket/impl/ws_parser.hpp>
#include <restinio/websocket/impl/ws_protocol_validator.hpp>

#include <restinio/utils/impl/safe_uint_truncate.hpp>

#include <restinio/compiler_features.hpp>

namespace restinio
{

namespace websocket
{

namespace basic
{

namespace impl
{

using write_groups_queue_t = std::queue< write_group_t >;

//! Max possible size of websocket frame header (a part before payload).
constexpr size_t
websocket_header_max_size()
{ return {}; }

//
// ws_outgoing_data_t
//

//! A queue for outgoing buffers.
class ws_outgoing_data_t
{
	public:
		//! Add buffers to queue.
		void
		append( write_group_t wg )
		{ __builtin_trap() /* STUB: not implemented */; }

		std::optional< write_group_t >
		pop_ready_buffers()
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		//! A queue of buffers.
		write_groups_queue_t m_awaiting_write_groups;
};

//
// connection_input_t
//

//! Websocket input stuff.
struct connection_input_t
{
	connection_input_t( std::size_t buffer_size )
		:	m_buf{ buffer_size }
	{ __builtin_trap() /* STUB: not implemented */; }

	//! websocket parser.
	ws_parser_t m_parser;

	//! Input buffer.
	restinio::impl::fixed_buffer_t m_buf;

	//! Current payload.
	std::string m_payload;

	//! Prepare parser for reading new http-message.
	void
	reset_parser_and_payload()
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// ws_connection_t
//

//! Context for handling websocket connections.
template <
		typename Traits,
		typename WS_Message_Handler >
class ws_connection_t final
	:	public ws_connection_base_t
	,	public restinio::impl::executor_wrapper_t< typename Traits::strand_t >
{
		using executor_wrapper_base_t = restinio::impl::executor_wrapper_t< typename Traits::strand_t >;

	public:
		using message_handler_t = WS_Message_Handler;

		using timer_manager_t = typename Traits::timer_manager_t;
		using timer_manager_handle_t = std::shared_ptr< timer_manager_t >;
		using timer_guard_t = typename timer_manager_t::timer_guard_t;
		using logger_t = typename Traits::logger_t;
		using strand_t = typename Traits::strand_t;
		using stream_socket_t = typename Traits::stream_socket_t;
		using lifetime_monitor_t =
			typename connection_count_limit_types<Traits>::lifetime_monitor_t;

		using ws_weak_handle_t = std::weak_ptr< ws_t >;

		ws_connection_t(
			//! Connection id.
			connection_id_t conn_id,
			//! Data inherited from http-connection.
			//! \{
			restinio::impl::connection_settings_handle_t< Traits > settings,
			stream_socket_t socket,
			lifetime_monitor_t lifetime_monitor,
			//! \}
			message_handler_t msg_handler )
			:	ws_connection_base_t{ conn_id }
			,	executor_wrapper_base_t{ socket.get_executor() }
			,	m_settings{ std::move( settings ) }
			,	m_socket{ std::move( socket ) }
			,	m_lifetime_monitor{ std::move( lifetime_monitor ) }
			,	m_timer_guard{ m_settings->create_timer_guard() }
			,	m_input{ websocket_header_max_size() }
			,	m_msg_handler{ std::move( msg_handler ) }
			,	m_logger{ *( m_settings->m_logger ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		ws_connection_t( const ws_connection_t & ) = delete;
		ws_connection_t( ws_connection_t && ) = delete;
		ws_connection_t & operator = ( const ws_connection_t & ) = delete;
		ws_connection_t & operator = ( ws_connection_t && ) = delete;

		~ws_connection_t() override
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Shutdown websocket.
		virtual void
		shutdown() override
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Kill websocket.
		virtual void
		kill() override
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Start reading ws-messages.
		void
		init_read( ws_handle_t wsh ) override
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Write pieces of outgoing data.
		virtual void
		write_data(
			write_group_t wg,
			bool is_close_frame ) override
		{ __builtin_trap() /* STUB: not implemented */; }
	private:
		//! Standard close routine.
		/*!
		 * @note
		 * This method is noexcept since v.0.6.0.
		 */
		void
		close_impl() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Start waiting for close-frame.
		void
		start_waiting_close_frame_only()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Close WebSocket connection in a graceful manner.
		void
		graceful_close()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Send close frame to peer.
		void
		send_close_frame_to_peer( std::string payload )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Send close frame to peer.
		void
		send_close_frame_to_peer(
			status_code_t code,
			std::string desc = std::string{} )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Trigger an error.
		/*!
			Writes error message to log,
			closes socket,
			and sends close frame to user if necessary.

			@note
			This method is noexcept since v.0.6.0
		*/
		template< typename MSG_BUILDER >
		void
		trigger_error_and_close(
			status_code_t status,
			MSG_BUILDER msg_builder ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }


		//! Start the process of reading ws messages from socket.
		void
		start_read_header()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Initiate read operation on socket to receive bytes for header.
		void
		consume_header_from_socket()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle read error (reading header or payload)
		void
		handle_read_error( const char * desc, const asio_ns::error_code & ec )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle read operation result, when reading header.
		void
		after_read_header(
			const asio_ns::error_code & ec,
			std::size_t length )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Parse header from internal buffer.
		void
		consume_header_from_buffer( const char * data, std::size_t length )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle parsed header.
		void
		handle_parsed_header( const message_details_t & md )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle parsed and valid header.
		void
		handle_parsed_and_valid_header( const message_details_t & md )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Start reading message payload.
		void
		start_read_payload(
			//! A pointer to the remainder of unfetched payload.
			char * payload_data,
			//! The size of the remainder of unfetched payload.
			std::size_t length_remaining,
			//! Validate payload and call handler.
			bool do_validate_payload_and_call_msg_handler = true )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle read operation result, when reading payload.
		void
		after_read_payload(
			char * payload_data,
			std::size_t length_remaining,
			const asio_ns::error_code & ec,
			std::size_t length,
			bool do_validate_payload_and_call_msg_handler = true )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Call user message handler with current message.
		void
		call_message_handler( message_handle_t close_frame )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Validates a part of received payload.
		bool
		validate_payload_part(
			char * payload_data,
			std::size_t length,
			std::size_t next_length_remaining )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle payload errors.
		void
		handle_invalid_payload( validation_state_t validation_result )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		call_handler_on_current_message()
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		call_close_handler_if_necessary( status_code_t status )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Implementation of writing data performed on the asio_ns::io_context.
		void
		write_data_impl( write_group_t wg, bool is_close_frame )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Checks if there is something to write,
		//! and if so starts write operation.
		void
		init_write_if_necessary()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Initiate write operation.
		void
		init_write()
		{ __builtin_trap() /* STUB: not implemented */; }

		// Use aliases for shorter names.
		using none_write_operation_t = ::restinio::impl::write_group_output_ctx_t::none_write_operation_t;
		using trivial_write_operation_t = ::restinio::impl::write_group_output_ctx_t::trivial_write_operation_t;
		using file_write_operation_t = ::restinio::impl::write_group_output_ctx_t::file_write_operation_t;

		void
		handle_current_write_ctx()
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		handle_trivial_write_operation( const trivial_write_operation_t & op )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Do post write actions for current write group.
		void
		finish_handling_current_write_ctx()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle write response finished.
		void
		after_write( const asio_ns::error_code & ec )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Common paramaters of a connection.
		restinio::impl::connection_settings_handle_t< Traits > m_settings;

		//! Connection.
		stream_socket_t m_socket;

		/*!
		 * @brief Monitor of the connection lifetime.
		 *
		 * @since v.0.6.12
		 */
		lifetime_monitor_t m_lifetime_monitor;

		//! Timers.
		//! \{
		static ws_connection_t &
		cast_to_self( tcp_connection_ctx_base_t & base )
		{ __builtin_trap() /* STUB: not implemented */; }

		virtual void
		check_timeout( tcp_connection_ctx_handle_t & self ) override
		{ __builtin_trap() /* STUB: not implemented */; }

		std::chrono::steady_clock::time_point m_write_operation_timeout_after;
		std::chrono::steady_clock::time_point m_close_frame_from_peer_timeout_after =
			std::chrono::steady_clock::time_point::max();
		tcp_connection_ctx_weak_handle_t m_prepared_weak_ctx;
		timer_guard_t m_timer_guard;

		void
		check_timeout_impl()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! schedule next timeout checking.
		void
		init_next_timeout_checking()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Start guard write operation if necessary.
		void
		guard_write_operation()
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		guard_close_frame_from_peer_operation()
		{ __builtin_trap() /* STUB: not implemented */; }
		//! \}

		//! Input routine.
		connection_input_t m_input;

		//! Helper for validating protocol.
		ws_protocol_validator_t m_protocol_validator{ true };

		//! Websocket message handler provided by user.
		message_handler_t m_msg_handler;

		//! Logger for operation
		logger_t & m_logger;

		//! Write to socket operation context.
		restinio::impl::write_group_output_ctx_t m_write_output_ctx;

		//! Output buffers queue.
		ws_outgoing_data_t m_outgoing_data;

		//! A waek handler for owning ws_t to use it when call message handler.
		ws_weak_handle_t m_websocket_weak_handle;

		//! Websocket output states.
		enum class write_state_t
		{
			//! Able to append outgoing data.
			write_enabled,
			//! No more outgoing data can be added (e.g. close-frame was sent).
			write_disabled
		};

		//! A state of a websocket output.
		write_state_t m_write_state = write_state_t::write_enabled;

		//! Websocket input states.
		enum class read_state_t
		{
			//! Reads any type of frame and serve it to user.
			read_any_frame,
			//! Reads only close frame: skip all frames until close-frame.
			read_only_close_frame,
			//! Do not read anything (before activation).
			read_nothing
		};

		//! A state of a websocket input.
		read_state_t m_read_state = read_state_t::read_nothing;

		//! A helper class for running exclusive action.
		//! Only a first action will run.
		class one_shot_action_t
		{
			public:
				template < typename Action >
				void
				run_if_first( Action && action ) noexcept(noexcept(action()))
				{ __builtin_trap() /* STUB: not implemented */; }

				//! Disable ation: action will not be executed even on a first shot.
				void
				disable()
				{ __builtin_trap() /* STUB: not implemented */; }

			private:
				bool m_not_executed_yet{ true };
		};

		one_shot_action_t m_close_frame_to_user;
		one_shot_action_t m_close_frame_to_peer;
		one_shot_action_t m_close_impl;
};

} /* namespace impl */

} /* namespace basic */

} /* namespace websocket */

} /* namespace restinio */
