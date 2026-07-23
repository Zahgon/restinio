/*
	restinio
*/

/*!
	Coordinator for process od sending responses with
	respect to http pipeline technique and chunk transfer.
*/

#pragma once

#include <restinio/impl/include_fmtlib.hpp>

#include <restinio/utils/suppress_exceptions.hpp>

#include <restinio/exception.hpp>
#include <restinio/request_handler.hpp>
#include <restinio/buffers.hpp>

#include <string>
#include <deque>
#include <optional>


namespace restinio
{

namespace impl
{

using write_groups_container_t = std::vector< write_group_t >;

//
// response_context_t
//

//! A context for a single response.
class response_context_t
{
	public:
		//! Access write-groups container (used in unit tests)
		friend write_groups_container_t &
		utest_access( response_context_t & ctx )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Reinitialize context.
		void
		reinit(
			//! New request id.
			request_id_t request_id ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Put write group to data queue.
		void
		enqueue_group( write_group_t wg )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Is context empty.
		bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

		//! Extract write group from data queue.
		write_group_t
		dequeue_group() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get id of associated request.
		auto request_id() const noexcept { __builtin_trap() /* STUB: not implemented */; }

		//! Get flags of corrent response data flow.
		void
		response_output_flags( response_output_flags_t flags ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get flags of corrent response data flow.
		auto
		response_output_flags() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Is response data of a given request is complete.
		bool
		is_complete() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		request_id_t m_request_id{ 0 };

		//! Unsent responses parts.
		write_groups_container_t m_write_groups;

		//! Response flags
		response_output_flags_t
			m_response_output_flags{
				response_parts_attr_t::not_final_parts,
				response_connection_attr_t::connection_keepalive };
};

//
// response_context_table_t
//

//! Helper storage for responses' contexts.
class response_context_table_t
{
	public:
		response_context_table_t( std::size_t max_elements_count )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! If table is empty.
		bool
		empty() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! If table is full.
		bool
		is_full() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get first context.
		response_context_t &
		front() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get last context.
		response_context_t &
		back() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get context of specified request.
		response_context_t *
		get_by_req_id( request_id_t req_id ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Insert new context into queue.
		void
		push_response_context( request_id_t req_id )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Remove the first context from queue.
		void
		pop_response_context()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Remove the first context from queue with the check for
		//! emptiness of the queue.
		/*!
		 * @note
		 * This method is noexcept and indended to be used in noexcept
		 * context. But the emptiness of the queue should be checked
		 * before the call of this method.
		 *
		 * @since v.0.6.0
		 */
		void
		pop_response_context_nonchecked() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		std::size_t
		get_real_index( request_id_t req_id ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		std::vector< response_context_t > m_contexts;
		std::size_t m_first_element_index{0};
		std::size_t m_elements_exists{0};
};

//
// response_coordinator_t
//

//! Coordinator for process of sending responses with
//! respect to http pipeline technique and chunk transfer.
/*
	Keeps track of maximum N (max_req_count) pipelined requests,
	gathers pieces (write groups) of responses and provides access to
	ready-to-send buffers on demand.
*/
class response_coordinator_t
{
	public:
		response_coordinator_t(
			//! Maximum count of requests to keep track of.
			std::size_t max_req_count )
			:	m_context_table{ max_req_count }
		{ __builtin_trap() /* STUB: not implemented */; }

		/** @name Response coordinator state.
		 * @brief Various state flags.
		*/
		///@{
		bool closed() const noexcept { __builtin_trap() /* STUB: not implemented */; }
		bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }
		bool is_full() const noexcept { __builtin_trap() /* STUB: not implemented */; }
		///@}

		//! Check if it is possible to accept more requests.
		bool
		is_able_to_get_more_messages() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Create a new request and reserve context for its response.
		request_id_t
		register_new_request()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Add outgoing data for specified request.
		void
		append_response(
			//! Request id the responses parts are for.
			request_id_t req_id,
			//! Resp output flag.
			response_output_flags_t response_output_flags,
			//! The parts of response.
			write_group_t wg )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Extract a portion of data available for write.
		/*!
			Data (if available) is wrapped in an instance of write_group_t.
			It can have a stats line mark (that is necessary for logging)
			and a notificator that must be invoked after the write operation
			of a given group completes.
		*/
		std::optional< std::pair< write_group_t, request_id_t > >
		pop_ready_buffers()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Remove all contexts.
		/*!
			Invoke write groups after-write callbacks with error status.

			@note
			Since v.0.6.0 this method is noexcept
		*/
		void
		reset() noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		//! Counter for asigining id to new requests.
		request_id_t m_request_id_counter{ 0 };

		//! Indicate whether a response with connection close flag was emitted.
		bool m_connection_closed_response_occured{ false };

		//! A storage for resp-context items.
		response_context_table_t m_context_table;
};

} /* namespace impl */

} /* namespace restinio */
