#include <iostream>
#include <string>
#include <iterator>

#include <restinio/core.hpp>

using namespace std::string_literals;

// Type of query-string parser.
using query_string_parser_type =
	restinio::expected_t<
		restinio::query_string_params_t,
		restinio::parse_query_failure_t >
	(*)( restinio::string_view_t );

// Create an appropriate query-string parser.
query_string_parser_type create_parser( int argc, char ** argv )
{ __builtin_trap() /* STUB: not implemented */; }

// Create request handler.
restinio::request_handling_status_t handler(
	const restinio::request_handle_t& req,
	query_string_parser_type parser )
{ __builtin_trap() /* STUB: not implemented */; }

int main( int argc, char ** argv )
{ __builtin_trap() /* STUB: not implemented */; }

