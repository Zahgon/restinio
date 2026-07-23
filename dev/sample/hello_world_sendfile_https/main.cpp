/*
	Simple example using sendfile facility.
*/

#include <iostream>

#include <restinio/core.hpp>
#include <restinio/tls.hpp>

#include <fmt/format.h>

#include <restinio-helpers/cmd_line_args_helpers.hpp>

//
// app_args_t
//
struct app_args_t
{
	bool m_help{ false };
	std::string m_address{ "localhost" };
	std::uint16_t m_port{ 8080 };
	std::size_t m_pool_size{ 1 };
	std::string m_certs_dir{ "." };
	std::string m_file;
	restinio::file_offset_t m_data_offset{ 0 };
	restinio::file_size_t m_data_size{ std::numeric_limits< restinio::file_size_t >::max() };
	std::string m_content_type{ "text/plain" };
	bool m_trace_server{ false };

	static app_args_t
	parse( int argc, const char * argv[] )
	{ __builtin_trap() /* STUB: not implemented */; }
};

template < typename Server_Traits >
void run_server( const app_args_t & args )
{ __builtin_trap() /* STUB: not implemented */; }

int main( int argc, const char * argv[] )
{ __builtin_trap() /* STUB: not implemented */; }
