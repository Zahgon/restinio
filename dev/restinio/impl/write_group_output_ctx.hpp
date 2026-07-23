/*
	restinio
*/

/*!
	Helper output context for writing buffers to output stream (socket).
*/

#pragma once

#include <restinio/asio_include.hpp>

#include <restinio/buffers.hpp>
#include <restinio/impl/sendfile_operation.hpp>

#include <restinio/compiler_features.hpp>

#include <optional>
#include <variant>
#include <vector>

namespace restinio
{

namespace impl
{

using asio_bufs_container_t = std::vector< asio_ns::const_buffer >;

//
// write_group_output_ctx_t
//

//! Helper class for writting response data.
/*!
	The usage scenario is some kind of the following:
	\code{.cpp}
	  write_group_output_ctx_t output_ctx;
	  wtite_group_t wg = ...

	  // Feed write group to context:
	  output_ctx.start_next_write_group( std::move( wg ) );

	  try
	  {
	    // start handling loop:
	    for(
	      // Extract next solid output piece.
	      auto wo = output_ctx.extract_next_write_operation();
	      // Are we done with consuming a given write_group_t instance?
	      !std::holds_alternative< none_write_operation_t >( wo );
	      // Get next output piece.
	      wo = output_ctx.extract_next_write_operation() )
	    {
	      if( std::holds_alternative< trivial_write_operation_t >( wo ) )
	      {
	        handle_trivial_bufs( std::get< trivial_write_operation_t >( wo ) );
	      }
	      else
	      {
	        handle_sendfile( std::get< file_write_operation_t >( wo ) );
	      }
	    }

	    // Finalize.
	    output_ctx.finish_write_group();
	  }
	  catch( ec ) // asio error code
	  {
	    // Loop failed, so we finish write group abnormally.
	    output_ctx.fail_write_group( ec )
	  }
	\endcode

	Of course, the real usage is complicated by spreading in time and
	running plenty of other logic cooperatively.

*/
class write_group_output_ctx_t
{
	//! Get the maximum number of buffers that can be written with
	//! gather write operation.
	static constexpr auto
	max_iov_len() noexcept
	{ return {}; }

	public:
		//! Contruct an object.
		/*
			Space for m_asio_bufs is reserved to be ready to store max_iov_len() asio bufs.
		*/
		write_group_output_ctx_t()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Trivial write operaton.
		/*!
			Presented with a vector of ordinary buffers (data-size objects).
		*/
		class trivial_write_operation_t
		{
				friend class write_group_output_ctx_t;

				explicit trivial_write_operation_t(
					//! Container of asio buf objects.
					const asio_bufs_container_t & asio_bufs,
					//! Total size of data represented by buffers.
					std::size_t total_size ) noexcept
					:	m_asio_bufs{ &asio_bufs }
					,	m_total_size{ total_size }
				{ __builtin_trap() /* STUB: not implemented */; }

			public:
				trivial_write_operation_t( const trivial_write_operation_t & ) = default;
				trivial_write_operation_t & operator = ( const trivial_write_operation_t & ) = default;

				trivial_write_operation_t( trivial_write_operation_t && ) = default;
				trivial_write_operation_t & operator = ( trivial_write_operation_t && ) = default;

				//! Get buffer "iovec" for performing gather write.
				const std::vector< asio_ns::const_buffer > &
				get_trivial_bufs() const noexcept
				{ __builtin_trap() /* STUB: not implemented */; }

				//! The size of data within this operation.
				auto size() const noexcept { __builtin_trap() /* STUB: not implemented */; }

			private:
				const asio_bufs_container_t * m_asio_bufs;
				size_t m_total_size;
		};

		//! Write operaton using sendfile.
		class file_write_operation_t
		{
				friend class write_group_output_ctx_t;

				explicit file_write_operation_t(
					sendfile_t & sendfile,
					sendfile_operation_shared_ptr_t & sendfile_operation ) noexcept
					:	m_sendfile{ &sendfile }
					,	m_sendfile_operation{ &sendfile_operation }
				{ __builtin_trap() /* STUB: not implemented */; }

			public:
				file_write_operation_t( const file_write_operation_t & ) = default;
				file_write_operation_t & operator = ( const file_write_operation_t & ) = default;

				file_write_operation_t( file_write_operation_t && ) = default;
				file_write_operation_t & operator = ( file_write_operation_t && ) = default;

				//! Start a sendfile operation.
				/*!
					@note
					Since v.0.4.9 it is non-const method. This is necessary
					to get a non-const reference to sendfile operation.
				*/
				template< typename Socket, typename After_Write_CB >
				void
				start_sendfile_operation(
					default_asio_executor executor,
					Socket & socket,
					After_Write_CB after_sendfile_cb )
				{ __builtin_trap() /* STUB: not implemented */; }

				//! Get the timelimit on this sendfile operation.
				auto
				timelimit() const noexcept
				{ __builtin_trap() /* STUB: not implemented */; }

				//! Reset write operation context.
				/*!
				 * @note
				 * Since v.0.6.0 this method is noexcept.
				 */
				void
				reset() noexcept
				{ __builtin_trap() /* STUB: not implemented */; }

				//! Get the size of sendfile operation.
				auto size() const noexcept { __builtin_trap() /* STUB: not implemented */; }

			private:
				//! A pointer to sendfile.
				sendfile_t * m_sendfile; // Pointer is used to be able to copy/assign.

				//! A curernt sendfile operation.
				/*!
					This context must be external to
					file_write_operation_t instance (in order to avoid circle links).
				*/
				sendfile_operation_shared_ptr_t * m_sendfile_operation;
		};

		//! None write operation.
		/*!
			When extract_next_write_operation() returns a variant with
			none_write_operation_t instance it means that current write group
			was handled to the end of its buffer sequence.
		*/
		struct none_write_operation_t {};

		//! Check if data is trunsmitting now
		bool transmitting() const noexcept { __builtin_trap() /* STUB: not implemented */; }

		//! Start handlong next write group.
		void
		start_next_write_group( std::optional< write_group_t > next_wg ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! An alias for variant holding write operation specifics.
		using solid_write_operation_variant_t =
			std::variant<
				none_write_operation_t,
				trivial_write_operation_t,
				file_write_operation_t >;

		//! Get an object with next write operation to perform.
		solid_write_operation_variant_t
		extract_next_write_operation()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle current group write process failed.
		void
		fail_write_group( const asio_ns::error_code & ec )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Finish writing group normally.
		void
		finish_write_group()
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		//! Reset the write group and associated context.
		void
		reset_write_group()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Execute notification callback if necessary.
		void
		invoke_after_write_notificator_if_necessary( const asio_ns::error_code & ec )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Prepare write operation for trivial buffers.
		trivial_write_operation_t
		prepare_trivial_buffers_wo()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Prepare write operation for sendfile.
		file_write_operation_t
		prepare_sendfile_wo()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Real buffers with data.
		std::optional< write_group_t > m_current_wg;

		//! Keeps track of the next writable item stored in m_current_wg.
		/*!
			When emitting next solid write operation
			we need to know where the next starting item is.
		*/
		std::size_t m_next_writable_item_index{ 0 };

		//! Asio buffers storage.
		asio_bufs_container_t m_asio_bufs;

		//! Sendfile operation storage context.
		sendfile_operation_shared_ptr_t m_sendfile_operation;
};

} /* namespace impl */

} /* namespace restinio */
