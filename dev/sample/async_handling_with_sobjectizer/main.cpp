#include <restinio/core.hpp>

#include <so_5/all.hpp>

#include <random>

// Message for transfer requests from RESTinio's thread to processing thread.
struct handle_request
{
	restinio::request_handle_t m_req;
};

// Message for delaying actual requests processing.
struct timeout_elapsed
{
	restinio::request_handle_t m_req;
	std::chrono::milliseconds m_pause;
};

void processing_thread_func(const so_5::mchain_t& req_ch)
{ __builtin_trap() /* STUB: not implemented */; }

int main()
{ __builtin_trap() /* STUB: not implemented */; }

