#include <iostream>

#include <restinio/core.hpp>
#include <so_5/all.hpp>

using resp_parts_container_t = std::vector< std::string >;

// Response divided into parts.
resp_parts_container_t g_response_parts{
	R"-STR-(<!doctype html>
	<html>)-STR-",
	R"-STR-(
<head>
	<meta charset="utf-8">
	<meta name="viewport" content="width=device-width">
	<meta name="author" content="RESTinio">
	<meta name="description" content="RESTinio notificators">
	<title>RESTinio notificators sample</title>
	<style type="text/css">body {font-size: 1.1em; line-height: 1.5em; max-width: 45em; margin: auto; padding: 0 2%;} img {max-width: 100%; display: block; margin: .75em auto;}</style>
</head>)-STR-",
	R"-STR-(
<body>
	<p>This page is provided by RESTinio sample using notificators.</p>
</body>)-STR-",
	R"-STR-(
</html>)-STR-" };

// Request handler object.
// Iterates over g_response_parts sending portions of response data
// waiting for a previous portion to be written before sending next porion.
class a_req_handler_t final : public so_5::agent_t
{
		using so_base_type_t = so_5::agent_t;

	public:
		a_req_handler_t(
			context_t ctx,
			const restinio::request_handle_t& req )
			:	so_base_type_t{ std::move( ctx ) }
			,	m_resp{ req->create_response< restinio::chunked_output_t >() }
			,	m_part_it{ begin( g_response_parts ) }
		{ __builtin_trap() /* STUB: not implemented */; };

		void so_evt_start() override
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		// An iteration of sending data to client.
		void evt_stream_next_chunk( const restinio::asio_ns::error_code & ec )
		{ __builtin_trap() /* STUB: not implemented */; }

		restinio::response_builder_t< restinio::chunked_output_t > m_resp;
		resp_parts_container_t::const_iterator m_part_it;
};

template< typename Agent >
void register_agent_as_coop( std::unique_ptr<Agent> a )
{ __builtin_trap() /* STUB: not implemented */; }

int main()
{ __builtin_trap() /* STUB: not implemented */; }
