#include <iostream>

#include <restinio/core.hpp>

namespace sample
{

struct book_t
{
	book_t() = default;

	book_t(
		std::string author,
		std::string title )
		:	m_author{ std::move( author ) }
		,	m_title{ std::move( title ) }
	{ __builtin_trap() /* STUB: not implemented */; }

	std::string m_author;
	std::string m_title;
};

[[nodiscard]]
book_t
deserialize( std::string_view body )
{ __builtin_trap() /* STUB: not implemented */; }

using book_collection_t = std::vector< book_t >;

namespace rr = restinio::router;
using router_t = rr::express_router_t<>;

class books_handler_t
{
public :
	explicit books_handler_t( book_collection_t & books )
		:	m_books( books )
	{ __builtin_trap() /* STUB: not implemented */; }

	books_handler_t( const books_handler_t & ) = delete;
	books_handler_t( books_handler_t && ) = delete;

	auto on_books_list(
		const restinio::request_handle_t& req, rr::route_params_t ) const
	{ __builtin_trap() /* STUB: not implemented */; }

	auto on_book_get(
		const restinio::request_handle_t& req, rr::route_params_t params )
	{ __builtin_trap() /* STUB: not implemented */; }

	auto on_author_get(
		const restinio::request_handle_t& req, rr::route_params_t params )
	{ __builtin_trap() /* STUB: not implemented */; }

	auto on_new_book(
		const restinio::request_handle_t& req, rr::route_params_t )
	{ __builtin_trap() /* STUB: not implemented */; }

	auto on_book_update(
		const restinio::request_handle_t& req, rr::route_params_t params )
	{ __builtin_trap() /* STUB: not implemented */; }

	auto on_book_delete(
		const restinio::request_handle_t& req, rr::route_params_t params )
	{ __builtin_trap() /* STUB: not implemented */; }

private :
	book_collection_t & m_books;

	template < typename RESP >
	static RESP
	init_resp( RESP resp )
	{ __builtin_trap() /* STUB: not implemented */; }

	template < typename RESP >
	static void
	mark_as_bad_request( RESP & resp )
	{ __builtin_trap() /* STUB: not implemented */; }
};

auto server_handler( book_collection_t & book_collection )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace sample */

int main()
{ __builtin_trap() /* STUB: not implemented */; }
