#include <iostream>

#include <restinio/core.hpp>

// Class for connection state listener.
class connection_listener_t
{
	// Because method of connection_listener_t can be called from
	// different threads at the same time we have to protect connection
	// listener.
	std::mutex m_lock;

	static const char *
	cause_to_str( const restinio::connection_state::notice_t & notice ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

public:
	// This method will be called by RESTinio.
	void state_changed(
		const restinio::connection_state::notice_t & notice ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

// This is the request handler.
restinio::request_handling_status_t handler( const restinio::request_handle_t& req )
{ __builtin_trap() /* STUB: not implemented */; }

int main()
{ __builtin_trap() /* STUB: not implemented */; }
