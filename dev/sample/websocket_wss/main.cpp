#include <iostream>

#include <restinio/core.hpp>
#include <restinio/tls.hpp>
#include <restinio/websocket/websocket.hpp>

#include <fmt/format.h>

using router_t = restinio::router::express_router_t<>;

namespace rws = restinio::websocket::basic;

using traits_t =
	restinio::single_thread_tls_traits_t<
		restinio::asio_timer_manager_t,
		restinio::single_threaded_ostream_logger_t,
		router_t >;

using ws_registry_t = std::map< std::uint64_t, rws::ws_handle_t >;

auto server_handler( ws_registry_t & registry )
{ __builtin_trap() /* STUB: not implemented */; }

int main( int argc, char const *argv[] )
{ __builtin_trap() /* STUB: not implemented */; }
