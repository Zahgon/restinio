/*
	Simple example using restinio::transforms::zlib facility.
*/

#include <iostream>
#include <random>

#include <restinio/core.hpp>
#include <restinio/transforms/zlib.hpp>
#include <restinio/helpers/http_field_parsers/accept-encoding.hpp>

#include <fmt/format.h>

#include <restinio-helpers/cmd_line_args_helpers.hpp>

//
// app_args_t
//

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

std::string get_random_nums_str( std::size_t count )
{ __builtin_trap() /* STUB: not implemented */; }

using router_t = restinio::router::express_router_t<>;

namespace rtz = restinio::transforms::zlib;
namespace hfp = restinio::http_field_parsers;

auto make_transform_params(
	const restinio::request_t & req,
	const restinio::query_string_params_t & qp )
{ __builtin_trap() /* STUB: not implemented */; }

constexpr std::size_t count_threshold = 10000u;

template<typename Resp>
void setup_resp_headers( Resp & resp )
{ __builtin_trap() /* STUB: not implemented */; }

auto make_resp_for_small_count(
	const restinio::request_handle_t& req,
	const restinio::query_string_params_t & qp,
	std::size_t count )
{ __builtin_trap() /* STUB: not implemented */; }

auto make_resp_for_large_count(
	const restinio::request_handle_t& req,
	const restinio::query_string_params_t & qp,
	std::size_t count )
{ __builtin_trap() /* STUB: not implemented */; }

auto make_router()
{ __builtin_trap() /* STUB: not implemented */; }

template < typename Server_Traits >
void run_server( const app_args_t & args )
{ __builtin_trap() /* STUB: not implemented */; }

int main( int argc, const char * argv[] )
{ __builtin_trap() /* STUB: not implemented */; }
