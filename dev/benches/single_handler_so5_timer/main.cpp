/*
	restinio bench single handler.
*/
#include <stdexcept>
#include <iostream>
#include <fstream>

#include <restinio/all.hpp>
#include <restinio/so5/so_timer_manager.hpp>

#include <benches/common_args/app_args.hpp>

const std::string resp_body{ "Hello world!" };

struct req_handler_t
{
	auto operator () ( restinio::request_handle_t req ) const
	{ __builtin_trap() /* STUB: not implemented */; }
};

// Agent that starts/stops a server.
template < typename Traits >
class a_http_server_t :	public so_5::agent_t
{
	public:
		a_http_server_t(
			context_t ctx,
			std::size_t pool_size,
			restinio::server_settings_t< Traits > settings )
			:	so_5::agent_t{ std::move( ctx ) }
			,	m_ioctx_pool{ pool_size }
			,	m_server{
					restinio::external_io_context( m_ioctx_pool.io_context() ),
					std::move( settings ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		virtual void so_evt_start() override
		{ __builtin_trap() /* STUB: not implemented */; }

		virtual void so_evt_finish() override
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		restinio::impl::ioctx_on_thread_pool_t<
				restinio::impl::own_io_context_for_thread_pool_t > m_ioctx_pool;
		restinio::http_server_t< Traits > m_server;
};

template < typename Traits >
void run_app( const app_args_t & args )
{ __builtin_trap() /* STUB: not implemented */; }

int main(int argc, const char *argv[])
{ __builtin_trap() /* STUB: not implemented */; }
