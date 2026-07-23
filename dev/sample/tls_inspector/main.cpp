#include <iostream>

#include <restinio/core.hpp>
#include <restinio/tls.hpp>

#include <fmt/format.h>

class user_connections_t
{
public :
	user_connections_t() = default;
	user_connections_t( const user_connections_t & ) = delete;
	user_connections_t( user_connections_t && ) = delete;

	void add(
		restinio::connection_id_t conn_id,
		std::string user_name )
	{ __builtin_trap() /* STUB: not implemented */; }

	const std::string & query( restinio::connection_id_t conn_id ) const
	{ __builtin_trap() /* STUB: not implemented */; }

	void remove( restinio::connection_id_t conn_id ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

private :
	std::map< restinio::connection_id_t, std::string > m_data;
};

using user_connections_shptr_t = std::shared_ptr< user_connections_t >;

template < typename RESP >
RESP
init_resp( RESP resp )
{ __builtin_trap() /* STUB: not implemented */; }

namespace rr = restinio::router;
using router_t = rr::express_router_t<>;

std::string make_no_restrictions_body( const std::string & user )
{ __builtin_trap() /* STUB: not implemented */; }

std::string make_user_has_access_body( const std::string & user )
{ __builtin_trap() /* STUB: not implemented */; }

std::string make_user_has_no_access_body( const std::string & user )
{ __builtin_trap() /* STUB: not implemented */; }

auto server_handler( const user_connections_shptr_t& user_connections )
{ __builtin_trap() /* STUB: not implemented */; }

struct openssl_free_t {
	void operator()(void * ptr) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

std::string extract_user_name_from_client_certificate(
	const restinio::connection_state::tls_accessor_t & info )
{ __builtin_trap() /* STUB: not implemented */; }

class my_tls_inspector_t
{
public:
	explicit my_tls_inspector_t(
		user_connections_shptr_t user_connections )
		:	m_user_connections{ std::move(user_connections) }
	{ __builtin_trap() /* STUB: not implemented */; }

	void state_changed(
		const restinio::connection_state::notice_t & notice)
	{ __builtin_trap() /* STUB: not implemented */; }

public:
	user_connections_shptr_t m_user_connections;

	struct notice_visitor_t {
		user_connections_t & m_user_connections;
		const restinio::connection_state::notice_t & m_notice;

		void operator()(
			const restinio::connection_state::accepted_t & cause ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		void operator()(
			const restinio::connection_state::closed_t & ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void operator()(
			const restinio::connection_state::upgraded_to_websocket_t & ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }
	};
};

int main( int argc, const char * argv[] )
{ __builtin_trap() /* STUB: not implemented */; }
