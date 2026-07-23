#include <iostream>

#include <restinio/core.hpp>

#include <restinio/async_chain/fixed_size.hpp>

#include <restinio/helpers/http_field_parsers/basic_auth.hpp>
#include <restinio/helpers/http_field_parsers/try_parse_field.hpp>

#include <so_5/all.hpp>

#include <random>
#include <tuple>

using express_router_t = restinio::router::express_router_t<>;

// Message for transfer a request from RESTinio's thread to processing thread.
struct do_processing
{
	restinio::async_chain::unique_async_handling_controller_t<> m_controller;
};

// Helper function to set common fields in a response object.
template < typename RESP >
RESP
init_resp( RESP resp )
{ __builtin_trap() /* STUB: not implemented */; }

// Helper class to incapsulate actual "processing" of requests that
// require authentification.
class auth_performer
{
	// Stuff for generate random delays.
	std::mt19937 m_generator{ std::random_device{}() };
	std::uniform_int_distribution<> m_pause_generator{ 75, 750 };

	// Chain for sending messages related to authentification processing.
	const so_5::mchain_t m_processing_ch;

public:
	// Message to be send to perform "authentification".
	// Will be sent to processing_ch when auth credentials are extracted
	// from an incoming request.
	struct do_auth
	{
		std::string m_username;
		std::string m_password;

		restinio::async_chain::unique_async_handling_controller_t<> m_controller;
	};

	// Message to be send to generate a response with "unauthorized status".
	// This message may be a delayed message (in case if the current credentials
	// are not valid).
	struct ask_for_credentials
	{
		restinio::async_chain::unique_async_handling_controller_t<> m_controller;
	};

	auth_performer( so_5::mchain_t processing_ch )
		: m_processing_ch{ std::move(processing_ch) }
	{ __builtin_trap() /* STUB: not implemented */; }

	// Reaction to an incoming do_processing
	void on_do_processing( do_processing cmd )
	{ __builtin_trap() /* STUB: not implemented */; }

	// Reaction to an incoming do_auth message.
	void on_do_auth( do_auth cmd )
	{ __builtin_trap() /* STUB: not implemented */; }

	// Reaction to an incoming ask_for_credentials message.
	void on_ask_for_credentials( ask_for_credentials cmd )
	{ __builtin_trap() /* STUB: not implemented */; }
};

// Helper function for creation of a router for ordinary request processing.
[[nodiscard]]
std::shared_ptr< express_router_t > create_request_handler()
{ __builtin_trap() /* STUB: not implemented */; }

// Thread for authentification operations.
void auth_thread_func(const so_5::mchain_t& req_ch)
{ __builtin_trap() /* STUB: not implemented */; }

// Thread for final request processing operations.
void processing_thread_func( const so_5::mchain_t& req_ch )
{ __builtin_trap() /* STUB: not implemented */; }

int main()
{ __builtin_trap() /* STUB: not implemented */; }

