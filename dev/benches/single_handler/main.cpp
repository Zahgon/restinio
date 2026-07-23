/*
	restinio bench single handler.
*/
#include <stdexcept>
#include <iostream>
#include <fstream>

#include <restinio/all.hpp>

#include <benches/common_args/app_args.hpp>

const std::string resp_body{ "Hello world!" };

struct req_handler_t
{
	auto operator () ( restinio::request_handle_t req ) const
	{ __builtin_trap() /* STUB: not implemented */; }
};

template< typename Settings >
void
setup_common_values(
	const app_args_t & args,
	Settings & settings )
{ __builtin_trap() /* STUB: not implemented */; }

template< bool Use_Connection_Limits >
struct settings_tunner;

template<>
struct settings_tunner< false >
{
	template< typename Settings >
	static void
	tune( const app_args_t & args, Settings & settings )
	{ __builtin_trap() /* STUB: not implemented */; }
};

template<>
struct settings_tunner< true >
{
	template< typename Settings >
	static void
	tune( const app_args_t & args, Settings & settings )
	{ __builtin_trap() /* STUB: not implemented */; }
};

template < typename Traits >
void run_app( const app_args_t args )
{ __builtin_trap() /* STUB: not implemented */; }

struct multi_thread_no_limit_traits_t : public restinio::traits_t<
		restinio::asio_timer_manager_t,
		restinio::null_logger_t,
		req_handler_t >
{};

struct multi_thread_with_limit_traits_t : public restinio::traits_t<
		restinio::asio_timer_manager_t,
		restinio::null_logger_t,
		req_handler_t >
{
	static constexpr bool use_connection_count_limiter = true;
};

struct single_thread_no_limit_traits_t : public restinio::single_thread_traits_t<
		restinio::asio_timer_manager_t,
		restinio::null_logger_t,
		req_handler_t >
{};

struct single_thread_with_limit_traits_t : public restinio::single_thread_traits_t<
		restinio::asio_timer_manager_t,
		restinio::null_logger_t,
		req_handler_t >
{
	static constexpr bool use_connection_count_limiter = true;
};

int main(int argc, const char *argv[])
{ __builtin_trap() /* STUB: not implemented */; }
