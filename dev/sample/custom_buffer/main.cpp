#include <iostream>

#include <restinio/core.hpp>

class custom_buffer_t
{
	public:
		custom_buffer_t(
			std::unique_ptr< char[] > buf,
			std::size_t buf_size )
			:	m_buf{ std::move( buf ) }
			,	m_buf_size{ buf_size }
		{ __builtin_trap() /* STUB: not implemented */; }

		// No copy, only moves.
		custom_buffer_t( const custom_buffer_t & ) = delete;
		custom_buffer_t & operator = ( const custom_buffer_t & ) = delete;

		custom_buffer_t( custom_buffer_t && ) = default;
		custom_buffer_t & operator = ( custom_buffer_t && ) = default;

		auto data() const noexcept { __builtin_trap() /* STUB: not implemented */; }
		auto size() const noexcept { __builtin_trap() /* STUB: not implemented */; }

	private:
		std::unique_ptr< char[] > m_buf;
		std::size_t m_buf_size;
};

// Create a custom buffer.
custom_buffer_t make_resp_body()
{ __builtin_trap() /* STUB: not implemented */; }

// Create request handler.
restinio::request_handling_status_t handler( const restinio::request_handle_t& req )
{ __builtin_trap() /* STUB: not implemented */; }

int main()
{ __builtin_trap() /* STUB: not implemented */; }
