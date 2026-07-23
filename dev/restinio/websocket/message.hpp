/*
	restinio
*/

/*!
	WebSocket messgage handler definition.
*/

#pragma once

#include <functional>

#include <restinio/utils/impl/bitops.hpp>
#include <restinio/string_view.hpp>

namespace restinio
{

namespace websocket
{

namespace basic
{

#define RESTINIO_WEBSOCKET_OPCODES_MAP( RESTINIO_GEN ) \
	RESTINIO_GEN( continuation_frame,     0x00 ) \
	RESTINIO_GEN( text_frame,             0x01 ) \
	RESTINIO_GEN( binary_frame,           0x02 ) \
	RESTINIO_GEN( connection_close_frame, 0x08 ) \
	RESTINIO_GEN( ping_frame,             0x09 ) \
	RESTINIO_GEN( pong_frame,             0x0A )

//
// opcode_t
//

enum class opcode_t : std::uint8_t
{
#define RESTINIO_WEBSOCKET_OPCODES_GEN( name, code ) name = code,
	RESTINIO_WEBSOCKET_OPCODES_MAP( RESTINIO_WEBSOCKET_OPCODES_GEN )
#undef RESTINIO_WEBSOCKET_OPCODES_GEN
	unknown_frame = 0x0F
};

//! Helper sunction to get method string name.
inline const char *
opcode_to_string( opcode_t opcode )
{ __builtin_trap() /* STUB: not implemented */; }

inline bool
is_valid_opcode( opcode_t opcode )
{ __builtin_trap() /* STUB: not implemented */; }

//
//  status_code_t
//

enum class status_code_t : std::uint16_t
{
	normal_closure = 1000,
	going_away = 1001,
	protocol_error = 1002,
	cant_accept_data = 1003,
	no_status_provided = 1005,
	connection_lost = 1006,
	invalid_message_data = 1007,
	policy_violation = 1008,
	too_big_message = 1009,
	more_extensions_expected = 1010,
	unexpected_condition = 1011
};

inline std::string
status_code_to_bin( status_code_t code )
{ __builtin_trap() /* STUB: not implemented */; }

inline status_code_t
status_code_from_bin( string_view_t data )
{ __builtin_trap() /* STUB: not implemented */; }

//
// final_frame_flag_t
//

//! WS frame (message) "final"/"not final" flag.
enum class final_frame_flag_t : std::uint8_t { final_frame, not_final_frame };

constexpr final_frame_flag_t final_frame = final_frame_flag_t::final_frame;
constexpr final_frame_flag_t not_final_frame = final_frame_flag_t::not_final_frame;

//
// message_t
//

//! WebSocket message.
class message_t final
	:	public std::enable_shared_from_this< message_t >
{
	public:

		message_t() = default;

		message_t(
			final_frame_flag_t final_flag,
			opcode_t opcode )
			:	m_final_flag{ final_flag }
			,	m_opcode{ opcode }
		{ __builtin_trap() /* STUB: not implemented */; }

		message_t(
			final_frame_flag_t final_flag,
			opcode_t opcode,
			std::string payload )
			:	m_final_flag{ final_flag }
			,	m_opcode{ opcode }
			,	m_payload{ std::move( payload ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get final flag.
		final_frame_flag_t
		final_flag() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		set_final_flag( final_frame_flag_t final_flag ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		bool
		is_final() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		opcode_t
		opcode() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		set_opcode( opcode_t opcode ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		const std::string&
		payload() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		std::string&
		payload() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		set_payload( std::string str )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		//! Final flag.
		final_frame_flag_t m_final_flag{ final_frame };

		//! Opcode.
		opcode_t m_opcode = opcode_t::continuation_frame;

		//! Websocket message payload.
		std::string m_payload;
};

//! Request handler, that is the type for calling request handlers.
using message_handle_t = std::shared_ptr< message_t >;

//
// default_request_handler_t
//

using default_message_handler_t =
		std::function< void ( message_handle_t ) >;

} /* namespace basic */

} /* namespace websocket */

} /* namespace restinio */
