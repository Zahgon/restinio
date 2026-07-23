/*
	Simple example using restinio::transforms::zlib facility.
*/

#include <iostream>
#include <random>

#include <restinio/core.hpp>
#include <restinio/transforms/zlib.hpp>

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
	bool m_trace_server{ false };

	static app_args_t
	parse( int argc, const char * argv[] )
	{ __builtin_trap() /* STUB: not implemented */; }
};

using router_t = restinio::router::express_router_t<>;

namespace rtz = restinio::transforms::zlib;

auto make_router()
{ __builtin_trap() /* STUB: not implemented */; }

template < typename Server_Traits >
void run_server( const app_args_t & args )
{ __builtin_trap() /* STUB: not implemented */; }

int main( int argc, const char * argv[] )
{ __builtin_trap() /* STUB: not implemented */; }
