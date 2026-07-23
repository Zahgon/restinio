/*
	restinio
*/

/*!
	WebSocket messgage handler definition.
*/

#pragma once

#include <functional>

#include <restinio/websocket/message.hpp>
#include <restinio/websocket/impl/ws_connection_base.hpp>
#include <restinio/websocket/impl/ws_connection.hpp>
#include <restinio/utils/base64.hpp>
#include <restinio/utils/sha1.hpp>

namespace restinio
{

namespace websocket
{

namespace basic
{

//
// ws_t
//

//! A WebSocket bind.
/*!
	An abstraction for websocket. User have to keep this handle during all the period
	that websocket is used. It must be stored in a `shared_ptr<ws_t>` (ws_handle_t)
	and when the last reference on this handle is lost underlying connection will be closed.
*/
class ws_t
	:	public std::enable_shared_from_this< ws_t >
{
	public:
		//
		// activate()
		//

		//! Activate websocket: start receiving messages.
		friend void activate( ws_t & ws )
		{ __builtin_trap() /* STUB: not implemented */; }

		ws_t( const ws_t & ) = delete;
		ws_t( ws_t && ) = delete;
		ws_t & operator = ( const ws_t & ) = delete;
		ws_t & operator = ( ws_t && ) = delete;

		ws_t(
			impl::ws_connection_handle_t ws_connection_handle,
			endpoint_t remote_endpoint )
			:	m_ws_connection_handle{ std::move( ws_connection_handle ) }
			,	m_remote_endpoint{ std::move( remote_endpoint ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		~ws_t()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get connection id.
		/*!
			If connection exists then its id is returned,
			otherwise retursn zero.
		*/
		connection_id_t
		connection_id() const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Shutdown websocket: wait for all outgoing data to be sent,
		//! and close connection.
		void
		shutdown()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Kill websocket: close underlying tcp socket.
		//! Do not tolerate unsent outgoing data.
		void
		kill()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Send_websocket message.
		void
		send_message(
			final_frame_flag_t final_flag,
			opcode_t opcode,
			writable_item_t payload,
			write_status_cb_t wscb = write_status_cb_t{} )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		send_message( message_t msg, write_status_cb_t wscb = write_status_cb_t{} )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get the remote endpoint of the underlying connection.
		const endpoint_t & remote_endpoint() const noexcept { __builtin_trap() /* STUB: not implemented */; }

	private:
		impl::ws_connection_handle_t m_ws_connection_handle;

		//! Remote endpoint for this ws-connection.
		const endpoint_t m_remote_endpoint;
};

//! Alias for ws_t handle.
using ws_handle_t = std::shared_ptr< ws_t >;

//
// activation_t
//

//! Flags for websocket activation policies.
enum class activation_t
{
	//! Activate immediately after upgrade operation.
	immediate,
	//! User will initiate activation later.
	delayed
};

//
// upgrade()
//

//! Upgrade http-connection of a current request to a websocket connection.
template <
		typename Traits,
		typename WS_Message_Handler >
ws_handle_t
upgrade(
	//! Upgrade request.
	generic_request_type_from_traits_t<Traits> & req,
	//! Activation policy.
	activation_t activation_flag,
	//! Response header fields.
	http_header_fields_t upgrade_response_header_fields,
	//! Message handler.
	WS_Message_Handler ws_message_handler )
{ __builtin_trap() /* STUB: not implemented */; }

template <
		typename Traits,
		typename WS_Message_Handler >
auto
upgrade(
	generic_request_type_from_traits_t<Traits> & req,
	activation_t activation_flag,
	std::string sec_websocket_accept_field_value,
	WS_Message_Handler ws_message_handler )
{ __builtin_trap() /* STUB: not implemented */; }

template <
		typename Traits,
		typename WS_Message_Handler >
auto
upgrade(
	generic_request_type_from_traits_t<Traits> & req,
	activation_t activation_flag,
	std::string sec_websocket_accept_field_value,
	std::string sec_websocket_protocol_field_value,
	WS_Message_Handler ws_message_handler )
{ __builtin_trap() /* STUB: not implemented */; }

template <
		typename Traits,
		typename WS_Message_Handler >
auto
upgrade(
	generic_request_type_from_traits_t<Traits> & req,
	activation_t activation_flag,
	WS_Message_Handler ws_message_handler )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace basic */

} /* namespace websocket */

} /* namespace restinio */
