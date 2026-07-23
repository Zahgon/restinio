#include <iostream>

#include <restinio/core.hpp>

#include <restinio/sync_chain/growable_size.hpp>

#include <restinio/helpers/http_field_parsers/basic_auth.hpp>
#include <restinio/helpers/http_field_parsers/try_parse_field.hpp>

// Information about user permissions.
struct permissions_t
{
	bool m_admin_view{ false };
	bool m_stats_view{ false };
};

// Identification information for a user.
struct identity_t
{
	static constexpr int invalid_user = -1;

	int m_id{ invalid_user };
	permissions_t m_permissions;
};

// IDs for several users.
constexpr int user_guest = 1;
constexpr int user_junior = 2;
constexpr int user_senior = 3;

// Information about a user after the authentification attempt.
struct auth_result_t
{
	bool m_credentials_provided{ false };

	identity_t m_identity;
};

// Data to be incorporated to a request object.
struct per_request_data_t
{
	auth_result_t m_auth_result;
};

// User-data-factory for this example.
using per_request_data_factory_t = restinio::simple_extra_data_factory_t<
	per_request_data_t >;

// Express router should be tuned to be used with extra-data.
using express_router_t = restinio::router::generic_express_router_t<
		restinio::router::std_regex_engine_t,
		per_request_data_factory_t >;

template < typename RESP >
RESP
init_resp( RESP resp )
{ __builtin_trap() /* STUB: not implemented */; }

restinio::request_handling_status_t credentials_handler(
	const restinio::generic_request_handle_t< per_request_data_t > & req )
{ __builtin_trap() /* STUB: not implemented */; }

restinio::request_handling_status_t authorization_handler(
	const restinio::generic_request_handle_t< per_request_data_t > & req )
{ __builtin_trap() /* STUB: not implemented */; }

auto create_request_handler()
{ __builtin_trap() /* STUB: not implemented */; }

struct server_traits_t : public restinio::default_single_thread_traits_t
{
	using logger_t = restinio::single_threaded_ostream_logger_t;
	using extra_data_factory_t = per_request_data_factory_t;
	using request_handler_t = restinio::sync_chain::growable_size_chain_t<
		per_request_data_factory_t >;
};

int main()
{ __builtin_trap() /* STUB: not implemented */; }

