/*
	restinio
*/

/*!
	Builders for messages.
*/

#pragma once

#include <ctime>
#include <chrono>

#include <restinio/impl/include_fmtlib.hpp>

#include <restinio/common_types.hpp>
#include <restinio/http_headers.hpp>
#include <restinio/os.hpp>
#include <restinio/sendfile.hpp>
#include <restinio/impl/connection_base.hpp>

#include <restinio/impl/header_helpers.hpp>

namespace restinio
{

//
// make_date_field_value()
//

//! Format a timepoint to a string of a propper format.
inline std::string
make_date_field_value( std::time_t t )
{ __builtin_trap() /* STUB: not implemented */; }

inline std::string
make_date_field_value( std::chrono::system_clock::time_point tp )
{ __builtin_trap() /* STUB: not implemented */; }

//
// base_response_builder_t
//

template < typename Response_Builder >
class base_response_builder_t
{
	public:
		base_response_builder_t( const base_response_builder_t & ) = delete;
		base_response_builder_t & operator = ( const base_response_builder_t & ) = delete;

		base_response_builder_t( base_response_builder_t && ) noexcept = default;
		base_response_builder_t & operator =( base_response_builder_t && ) noexcept = default;

		virtual ~base_response_builder_t() = default;

		base_response_builder_t(
			http_status_line_t status_line,
			impl::connection_handle_t connection,
			request_id_t request_id,
			bool should_keep_alive )
			:	m_header{ std::move( status_line ) }
			,	m_connection{ std::move( connection ) }
			,	m_request_id{ request_id }
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Accessors for header.
		//! \{
		http_response_header_t &
		header() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		const http_response_header_t &
		header() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }
		//! \}

		//! Add header field.
		Response_Builder &
		append_header(
			std::string field_name,
			std::string field_value ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Add header field.
		Response_Builder &&
		append_header(
			std::string field_name,
			std::string field_value ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Add header field.
		Response_Builder &
		append_header( http_header_field_t http_header_field ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Add header field.
		Response_Builder &&
		append_header( http_header_field_t http_header_field ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Add header field.
		Response_Builder &
		append_header(
			http_field_t field_id,
			std::string field_value ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Add header field.
		Response_Builder &&
		append_header(
			http_field_t field_id,
			std::string field_value ) &&
		{ __builtin_trap() /* STUB: not implemented */; }


		//! Add header `Date` field.
		Response_Builder &
		append_header_date_field(
			std::chrono::system_clock::time_point tp =
				std::chrono::system_clock::now() ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Add header `Date` field.
		Response_Builder &&
		append_header_date_field(
			std::chrono::system_clock::time_point tp =
				std::chrono::system_clock::now() ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set connection close.
		Response_Builder &
		connection_close() & noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set connection close.
		Response_Builder &&
		connection_close() && noexcept
		{ __builtin_trap() /* STUB: not implemented */; }


		//! Set connection keep-alive.
		Response_Builder &
		connection_keep_alive() & noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		Response_Builder &&
		connection_keep_alive() && noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

	protected:
		std::size_t
		calculate_status_line_size() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		http_response_header_t m_header;

		impl::connection_handle_t m_connection;
		const request_id_t m_request_id;

		void
		throw_done_must_be_called_once() const
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		Response_Builder &
		upcast_reference() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }
};

//
// response_builder_t
//

//! Forbid arbitrary response_builder_t instantiations.
template < typename Response_Output_Strategy >
class response_builder_t
{
	response_builder_t() = delete;
};

//! Tag type for RESTinio controlled output response builder.
struct restinio_controlled_output_t {};

//! Simple standard response builder.
/*!
	Requires user to set header and body.
	Content length is automatically calculated.
	Once the data is ready, the user calls done() method
	and the resulting response is scheduled for sending.
*/
template <>
class response_builder_t< restinio_controlled_output_t > final
	:	public base_response_builder_t< response_builder_t< restinio_controlled_output_t > >
{
	public:
		using base_type_t =
			base_response_builder_t< response_builder_t< restinio_controlled_output_t > >;
		using self_type_t =
			response_builder_t< restinio_controlled_output_t >;

		response_builder_t( response_builder_t && ) = default;

		// Reuse construstors from base.
		using base_type_t::base_type_t;

		//! Set body.
		self_type_t &
		set_body( writable_item_t body ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set body.
		self_type_t &&
		set_body( writable_item_t body ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Append body.
		self_type_t &
		append_body( writable_item_t body_part ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Append body.
		self_type_t &&
		append_body( writable_item_t body_part ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Complete response.
		request_handling_status_t
		done( write_status_cb_t wscb = write_status_cb_t{} )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		self_type_t &
		set_body_impl( writable_item_t & body, std::size_t body_size )
		{ __builtin_trap() /* STUB: not implemented */; }

		self_type_t &
		append_body_impl( writable_item_t & body_part, std::size_t append_size )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		if_neccessary_reserve_first_element_for_header()
		{ __builtin_trap() /* STUB: not implemented */; }

		std::size_t m_body_size{ 0 };
		writable_items_container_t m_response_parts;
};

//! Tag type for user controlled output response builder.
struct user_controlled_output_t {};

//! User controlled response output builder.
/*!
	This type of output allows user
	to send body divided into parts.
	But it is up to user to set the correct
	Content-Length field.
*/
template <>
class response_builder_t< user_controlled_output_t > final
	:	public base_response_builder_t< response_builder_t< user_controlled_output_t > >
{
	public:
		using base_type_t =
			base_response_builder_t< response_builder_t< user_controlled_output_t > >;
		using self_type_t =
			response_builder_t< user_controlled_output_t >;

		response_builder_t( response_builder_t && ) = default;

		// Reuse construstors from base.
		using base_type_t::base_type_t;

		//! Manualy set content length.
		self_type_t &
		set_content_length( std::size_t content_length ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Manualy set content length.
		self_type_t &&
		set_content_length( std::size_t content_length ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set body (part).
		self_type_t &
		set_body( writable_item_t body ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set body (part).
		self_type_t &&
		set_body( writable_item_t body ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Append body.
		self_type_t &
		append_body( writable_item_t body_part ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Append body.
		self_type_t &&
		append_body( writable_item_t body_part ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Flush ready outgoing data.
		/*!
			Schedules for sending currently ready data.
		*/
		self_type_t &
		flush( write_status_cb_t wscb = write_status_cb_t{} ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Flush ready outgoing data.
		self_type_t &&
		flush( write_status_cb_t wscb = write_status_cb_t{} ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Complete response.
		request_handling_status_t
		done( write_status_cb_t wscb = write_status_cb_t{} )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		void
		send_ready_data(
			const impl::connection_handle_t & conn,
			response_parts_attr_t response_parts_attr,
			write_status_cb_t wscb )
		{ __builtin_trap() /* STUB: not implemented */; }

		self_type_t &
		set_body_impl( writable_item_t & body, std::size_t body_size )
		{ __builtin_trap() /* STUB: not implemented */; }

		self_type_t &
		append_body_impl( writable_item_t & body_part )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		if_neccessary_reserve_first_element_for_header()
		{ __builtin_trap() /* STUB: not implemented */; }


		//! Flag used by flush() function.
		bool m_header_was_sent{ false };

		//! Saved keep_alive attr actual at the point
		//! a header data was sent.
		/*!
			It is neccessary to guarantee that all parts of response
			will have the same response-connection-attr
			(keep-alive or close);
		*/
		bool m_should_keep_alive_when_header_was_sent{ true };

		//! Body accumulator.
		/*!
			For this type of output it contains a part of a body.
			On each flush it is cleared.
		*/
		writable_items_container_t m_response_parts;
};

//! Tag type for chunked output response builder.
struct chunked_output_t {};

//! Chunked transfer encoding output builder.
/*!
	This type of output sets transfer-encoding to chunked
	and expects user to set body using chunks of data.
*/
template <>
class response_builder_t< chunked_output_t > final
	:	public base_response_builder_t< response_builder_t< chunked_output_t > >
{
	public:
		using base_type_t =
			base_response_builder_t< response_builder_t< chunked_output_t > >;
		using self_type_t =
			response_builder_t< chunked_output_t >;

		response_builder_t(
			http_status_line_t status_line,
			impl::connection_handle_t connection,
			request_id_t request_id,
			bool should_keep_alive )
			:	base_type_t{
					std::move( status_line ),
					std::move( connection ),
					request_id,
					should_keep_alive }
		{ __builtin_trap() /* STUB: not implemented */; }

		response_builder_t( response_builder_t && ) = default;

		//! Append current chunk.
		self_type_t &
		append_chunk( writable_item_t chunk ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Append current chunk.
		self_type_t &&
		append_chunk( writable_item_t chunk ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Flush ready outgoing data.
		/*!
			Schedules for sending currently ready data.
		*/
		self_type_t &
		flush( write_status_cb_t wscb = write_status_cb_t{} ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Flush ready outgoing data.
		self_type_t &&
		flush( write_status_cb_t wscb = write_status_cb_t{} ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Complete response.
		request_handling_status_t
		done( write_status_cb_t wscb = write_status_cb_t{} )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		void
		send_ready_data(
			const impl::connection_handle_t & conn,
			response_parts_attr_t response_parts_attr,
			write_status_cb_t wscb )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		prepare_header_for_sending()
		{ __builtin_trap() /* STUB: not implemented */; }

		writable_items_container_t
		create_bufs( bool add_zero_chunk )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Flag used by flush() function.
		bool m_header_was_sent{ false };

		//! Saved keep_alive attr actual at the point
		//! a header data was sent.
		/*!
			It is neccessary to guarantee that all parts of response
			will have the same response-connection-attr
			(keep-alive or close);
		*/
		bool m_should_keep_alive_when_header_was_sent{ true };

		//! Chunks accumulator.
		writable_items_container_t m_chunks;
};

} /* namespace restinio */

