#include <iostream>
#include <map>

#include <restinio/core.hpp>

#include <fmt/format.h>

#include <restinio-helpers/cmd_line_args_helpers.hpp>

const char *
content_type_by_file_extention( const restinio::string_view_t & ext )
{ __builtin_trap() /* STUB: not implemented */; }

namespace rr = restinio::router;
using router_t = rr::express_router_t<>;

auto server_handler( const std::string & root_dir )
{ __builtin_trap() /* STUB: not implemented */; }

struct app_args_t
{
	bool m_help{ false };
	std::string m_address{ "localhost" };
	std::uint16_t m_port{ 8080 };
	std::size_t m_pool_size{ 1 };
	std::string m_root_dir{ "." };

	static app_args_t
	parse( int argc, const char * argv[] )
	{ __builtin_trap() /* STUB: not implemented */; }
};

int main( int argc, char const *argv[] )
{ __builtin_trap() /* STUB: not implemented */; }
