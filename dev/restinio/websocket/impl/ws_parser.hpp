/*
	restinio
*/

/*!
	Websocket.
*/

#pragma once

#include <restinio/exception.hpp>
#include <restinio/websocket/message.hpp>

#include <restinio/utils/impl/bitops.hpp>

#include <cstdint>
#include <vector>
#include <list>
#include <stdexcept>

namespace restinio
{

namespace websocket
{

namespace basic
{

//! Alias for byte.
using byte_t = unsigned char;

//! Bytes buffer.
using raw_data_t = std::string;

namespace impl
{

//! Websocket parser constants.
//! \{
constexpr size_t websocket_first_two_bytes_size = 2;
constexpr size_t websocket_max_payload_size_without_ext = 125;
constexpr size_t websocket_short_ext_payload_length = 2;
constexpr size_t websocket_long_ext_payload_length = 8;
constexpr size_t websocket_short_ext_len_code = 126;
constexpr size_t websocket_long_ext_len_code = 127;
constexpr size_t websocket_masking_key_size = 4;

constexpr byte_t bit_flag_7 = 0x80;
constexpr byte_t bit_flag_6 = 0x40;
constexpr byte_t bit_flag_5 = 0x20;
constexpr byte_t bit_flag_4 = 0x10;
constexpr byte_t opcode_mask = 0x0F;
constexpr byte_t payload_len_mask = 0x7F;
//! \}

//
// message_details_t
//

//! Websocket message class with more detailed protocol information.
class message_details_t
{
	public:
		message_details_t() = default;

		message_details_t(
			final_frame_flag_t final_flag,
			opcode_t opcode,
			size_t payload_len ) noexcept
			:	m_final_flag{ final_frame == final_flag }
			,	m_opcode{ opcode }
		{ __builtin_trap() /* STUB: not implemented */; }

		message_details_t(
			final_frame_flag_t final_flag,
			opcode_t opcode,
			size_t payload_len,
			std::uint32_t masking_key )
			:	m_final_flag{ final_frame == final_flag }
			,	m_opcode{ opcode }
			,	m_mask_flag( true )
			,	m_masking_key( masking_key )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get payload len.
		std::uint64_t
		payload_len() const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set masking key.
		void
		set_masking_key( std::uint32_t value )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Final flag.
		bool m_final_flag = true;

		//! Reserved flags.
		//! \{
		bool m_rsv1_flag = false;
		bool m_rsv2_flag = false;
		bool m_rsv3_flag = false;
		//! \}

		//! Opcode.
		opcode_t m_opcode = opcode_t::continuation_frame;

		//! Mask flag.
		bool m_mask_flag = false;

		//! Payload len.
		/*!
			It contains payload len or ext payload len code.
		*/
		std::uint8_t m_payload_len = 0;

		//! Ext payload len.
		std::uint64_t m_ext_payload_len = 0;

		//! Masking key.
		std::uint32_t m_masking_key = 0;

	private:

		//! Initialize payload len.
		/*!
			Set only payload length if value is lower than 126 or payload length
			and ext payload length otherwise.
		*/
		void
		init_payload_len( size_t payload_len )
		{ __builtin_trap() /* STUB: not implemented */; }
};

//
// expected_data_t
//

//! Data with expected size.
struct expected_data_t
{
	expected_data_t() = default;

	expected_data_t( size_t expected_size )
		:	m_expected_size{ expected_size }
	{ __builtin_trap() /* STUB: not implemented */; }

	//! Expected data size in bytes.
	size_t m_expected_size{0};

	//! Buffer for accumulating data.
	raw_data_t m_loaded_data;

	//! Check all bytes are loaded.
	bool
	all_bytes_loaded() const
	{ __builtin_trap() /* STUB: not implemented */; }

	//! Try to add one more byte to loaded data and check loaded data size.
	/*!
		\return true if loaded data size equals expected size.
		\return false otherwise.
	*/
	bool
	add_byte_and_check_size( byte_t byte )
	{ __builtin_trap() /* STUB: not implemented */; }

	//! Reset internal state on next expected data size.
	void
	reset( size_t expected_size )
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// read_number_from_big_endian_bytes
//

//! Read number from buffer with network bytes order.
template <typename T>
inline void
read_number_from_big_endian_bytes( T & number, const raw_data_t & data )
{ __builtin_trap() /* STUB: not implemented */; }

//
// write_number_to_big_endian_bytes
//

//! Save number to buffer with network bytes order.
template <int Bytes>
inline void
write_number_to_big_endian_bytes( std::uint64_t& number, raw_data_t & data )
{ __builtin_trap() /* STUB: not implemented */; }

//
// ws_parser_t
//

//! Websocket parser.
/*!
	This class can parse message from binary buffer.

	It is not necessary to have all buffer before parsing. Parser can process
	pieces of data and save intermediate state.
*/
class ws_parser_t
{
	public:

		//! Parse piece of data from buffer.
		size_t
		parser_execute( const char * data, size_t size )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Check header of current websocket message is parsed.
		bool
		header_parsed() const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Reset internal state.
		/*!
			Need to call this function before processing next message.
		*/
		void
		reset()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get current mesasge details.
		const message_details_t &
		current_message() const
		{ __builtin_trap() /* STUB: not implemented */; }

	private:

		//! Buffer for parts of websocket message with known size.
		/*!
			Default value is first 2 bytes for flags and opcode.
		*/
		expected_data_t m_expected_data{ websocket_first_two_bytes_size };

		//! Current websocket message details.
		message_details_t m_current_msg;

		//! Internal state.
		enum class state_t
		{
			waiting_for_first_2_bytes,
			waiting_for_ext_len,
			waiting_for_mask_key,
			header_parsed
		};

		//! Current state.
		state_t m_current_state = state_t::waiting_for_first_2_bytes;

		//! Process one byte of incoming buffer.
		void
		process_byte( byte_t byte )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Process first two bytes of message.
		/*!
			Parse flags, opcode, payload length and set new state.
		*/
		void
		process_first_2_bytes()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Process extended length.
		/*!
			Parse extended length and set new state.
		*/
		void
		process_extended_length()
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		//! Process extended length.
		/*!
			Parse masking key and set new state.
		*/
		process_masking_key()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Parse first two bytes of message from buffer.
		void
		parse_first_2_bytes(
			const raw_data_t & data )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Parse extended length from buffer.
		void
		parse_ext_payload_len(
			std::uint8_t payload_len,
			const raw_data_t & data )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Parse masking key from buffer.
		void
		parse_masking_key(
			bool mask_flag,
			const raw_data_t & data )
		{ __builtin_trap() /* STUB: not implemented */; }
};

//! Do msak/unmask operation with buffer.
inline void
mask_unmask_payload( std::uint32_t masking_key, raw_data_t & payload )
{ __builtin_trap() /* STUB: not implemented */; }

//! Serialize websocket message details into bytes buffer.
/*!
	\return buffer with written websocket message.
*/
inline raw_data_t
write_message_details( const message_details_t & message )
{ __builtin_trap() /* STUB: not implemented */; }

//! Serialize websocket message details into bytes buffer.
/*!
	\return buffer with written websocket message.
*/
inline raw_data_t
write_message_details(
	final_frame_flag_t final_flag,
	opcode_t opcode,
	size_t payload_len )
{ __builtin_trap() /* STUB: not implemented */; }

//! Serialize websocket message details into bytes buffer.
/*!
	\return buffer with written websocket message.
*/
inline raw_data_t
write_message_details(
	final_frame_flag_t final_flag,
	opcode_t opcode,
	size_t payload_len,
	std::uint32_t masking_key )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace impl */

} /* namespace basic */

} /* namespace websocket */

} /* namespace restinio */
