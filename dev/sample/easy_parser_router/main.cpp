#include <iostream>

#include <restinio/core.hpp>
#include <restinio/router/easy_parser_router.hpp>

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
namespace epr = restinio::router::easy_parser_router;

using router_t = rr::easy_parser_router_t;

using book_number_t = std::uint32_t;
using author_name_t = std::string;

class books_handler_t
{
public :
	explicit books_handler_t( book_collection_t & books )
		:	m_books( books )
	{ __builtin_trap() /* STUB: not implemented */; }

	books_handler_t( const books_handler_t & ) = delete;
	books_handler_t( books_handler_t && ) = delete;

	auto on_books_list(
		const restinio::request_handle_t& req ) const
	{ __builtin_trap() /* STUB: not implemented */; }

	auto on_book_get(
		const restinio::request_handle_t& req,
		const book_number_t booknum )
	{ __builtin_trap() /* STUB: not implemented */; }

	auto on_author_get(
		const restinio::request_handle_t& req,
		const author_name_t & author )
	{ __builtin_trap() /* STUB: not implemented */; }

	auto on_new_book(
		const restinio::request_handle_t& req )
	{ __builtin_trap() /* STUB: not implemented */; }

	auto on_book_update(
		const restinio::request_handle_t& req,
		const book_number_t booknum )
	{ __builtin_trap() /* STUB: not implemented */; }

	auto on_book_delete(
		const restinio::request_handle_t& req,
		const book_number_t booknum )
	{ __builtin_trap() /* STUB: not implemented */; }

private :
	book_collection_t & m_books;

	[[nodiscard]]
	bool
	is_valid_booknum( book_number_t booknum ) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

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
