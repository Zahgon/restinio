 /*
	Simple example that shows file upload functionality.
*/

#include <iostream>
#include <random>
#include <fstream>

#include <restinio/core.hpp>

#include <restinio/helpers/file_upload.hpp>

#include <fmt/format.h>

#include <restinio-helpers/cmd_line_args_helpers.hpp>

//
// app_args_t
//

struct app_args_t
{
	bool m_help{ false };
	std::string m_dest_folder{ "." };
	std::string m_address{ "localhost" };
	std::uint16_t m_port{ 8080 };
	std::size_t m_pool_size{ 1 };
	bool m_trace_server{ false };

	static app_args_t
	parse( int argc, const char * argv[] )
	{ __builtin_trap() /* STUB: not implemented */; }
};

using router_t = restinio::router::express_router_t<>;

void store_file_to_disk(
	const app_args_t & args,
	restinio::string_view_t file_name,
	restinio::string_view_t raw_content )
{ __builtin_trap() /* STUB: not implemented */; }

void save_file(
	const app_args_t & args,
	const restinio::request_handle_t & req )
{ __builtin_trap() /* STUB: not implemented */; }

auto make_router( const app_args_t & args )
{ __builtin_trap() /* STUB: not implemented */; }

template < typename Server_Traits >
void run_server( const app_args_t & args )
{ __builtin_trap() /* STUB: not implemented */; }

int main( int argc, const char * argv[] )
{ __builtin_trap() /* STUB: not implemented */; }

