#include <iostream>

#include <restinio/core.hpp>
#include <restinio/websocket/websocket.hpp>

#include <fmt/format.h>

using namespace std::chrono_literals;

namespace rr = restinio::router;
using router_t = rr::express_router_t<>;

namespace rws = restinio::websocket::basic;

namespace asio_ns = restinio::asio_ns;

using traits_t =
	restinio::traits_t<
		restinio::asio_timer_manager_t,
		restinio::single_threaded_ostream_logger_t,
		router_t >;

using http_server_t = restinio::http_server_t< traits_t >;

// Will be defined later, but we have to have that type right now.
class actual_handler_t;

using actual_handler_shptr_t = std::shared_ptr< actual_handler_t >;

// Type of registry with actual handlers.
using ws_registry_t = std::map< std::uint64_t, actual_handler_shptr_t >;

// The definition of the actual websocket handler.
//
// NOTE: this handler is not thread-safe and should be used
// only when RESTinio is run on a single thread!
//
class actual_handler_t final
	: public std::enable_shared_from_this< actual_handler_t >
{
private :
	// This timer will be used for checking activity of client.
	asio_ns::steady_timer m_timer;

	// Reference to the registry.
	// It is necessary to remove handler from it when close_frame is received.
	ws_registry_t & m_registry;

	// Will be set manually after successful upgrade.
	rws::ws_handle_t m_wsh;

	// Timestamp of last activity from a client.
	std::chrono::steady_clock::time_point m_last_activity_at;

	rws::opcode_t m_continued_frame_opcode;
	std::string m_continuation_frame_buffer;

public :
	actual_handler_t(
		asio_ns::io_context & io_ctx,
		ws_registry_t & registry )
		:	m_timer{ io_ctx }
		,	m_registry{ registry }
	{ __builtin_trap() /* STUB: not implemented */; }
	~actual_handler_t()
	{ __builtin_trap() /* STUB: not implemented */; }

	void start( rws::ws_handle_t wsh )
	{ __builtin_trap() /* STUB: not implemented */; }

	void on_message( rws::ws_handle_t wsh, rws::message_handle_t m )
	{ __builtin_trap() /* STUB: not implemented */; }

private :
	const std::chrono::steady_clock::duration m_ping_pause{ 5s };

	void schedule_next_ping()
	{ __builtin_trap() /* STUB: not implemented */; }

	void reschedule_timer()
	{ __builtin_trap() /* STUB: not implemented */; }
};

// This proxy will be used by RESTinio for calling actual_handler.
struct handler_proxy_t
{
	actual_handler_t & m_handler;

	handler_proxy_t(
		actual_handler_t & handler )
		:	m_handler{ handler }
	{ __builtin_trap() /* STUB: not implemented */; }

	void operator()( rws::ws_handle_t wsh, rws::message_handle_t m )
	{ __builtin_trap() /* STUB: not implemented */; }
};

auto server_handler( asio_ns::io_context & io_ctx, ws_registry_t & registry )
{ __builtin_trap() /* STUB: not implemented */; }

int main()
{ __builtin_trap() /* STUB: not implemented */; }
