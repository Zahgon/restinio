#include <algorithm>
#include <iostream>
#include <map>
#include <vector>

#include <restinio/core.hpp>

// Class for connection state listener and IP-blocker.
class blocker_t
{
	// Because method of blocker_t can be called from
	// different threads at the same time we have to protect connection
	// listener.
	std::mutex m_lock;

	// Type of container for storing information about existing connections.
	using connections_t = std::map<
			restinio::asio_ns::ip::address,
			std::vector< restinio::connection_id_t > >;

	// Info about actual connections.
	connections_t m_connections;

public:
	// This method will be calleb by RESTinio when a new connection
	// is accepted by HTTP-server.
	restinio::ip_blocker::inspection_result_t
	inspect(
		const restinio::ip_blocker::incoming_info_t & info ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

	// This method will be called by RESTinio when state of connection
	// is changed.
	void state_changed(
		const restinio::connection_state::notice_t & notice )
	{ __builtin_trap() /* STUB: not implemented */; }
};

// Actual request handler.
restinio::request_handling_status_t handler(
	restinio::asio_ns::io_context & ioctx,
	const restinio::request_handle_t& req)
{ __builtin_trap() /* STUB: not implemented */; }

int main()
{ __builtin_trap() /* STUB: not implemented */; }

