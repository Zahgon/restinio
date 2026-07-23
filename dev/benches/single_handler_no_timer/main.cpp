/*
	restinio bench single handler.
*/
#include <stdexcept>
#include <iostream>
#include <fstream>

#include <restinio/all.hpp>

#include <benches/common_args/app_args.hpp>

const std::string RESP_BODY{ "Hello world!" };

struct req_handler_t
{
	auto
	operator () ( restinio::request_handle_t req ) const
	{ __builtin_trap() /* STUB: not implemented */; }
};

template < typename TRAITS >
void
run_app( const app_args_t args )
{ __builtin_trap() /* STUB: not implemented */; }

int
main(int argc, const char *argv[] )
{ __builtin_trap() /* STUB: not implemented */; }
