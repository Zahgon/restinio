/*
 * RESTinio
 */

/*!
 * @file
 * @brief Stuff related to value of Host HTTP-field.
 *
 * @since v.0.6.9
 */

#pragma once

#include <restinio/helpers/http_field_parsers/basics.hpp>

#include <restinio/helpers/http_field_parsers/details/pct_encoded_symbols.hpp>

#include <variant>

namespace restinio
{

namespace http_field_parsers
{

namespace host_details
{

namespace ep_impl = restinio::easy_parser::impl;
namespace hfp_impl = restinio::http_field_parsers::impl;
namespace hfp_details = restinio::http_field_parsers::details;

//
// unreserved_predicate_t
//
/*!
 * @brief A preducate for symbol_producer_template that checks that
 * a symbol is unreserved symbol from RCF3986.
 *
 * See: https://tools.ietf.org/html/rfc3986#appendix-A
 *
 * @since v.0.6.9
 */
struct unreserved_predicate_t
{
	[[nodiscard]]
	bool
	operator()( const char actual ) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// unreserved_symbol_producer
//
/*!
 * @brief A factory for producer that extracts unreserved symbols.
 *
 * See: https://tools.ietf.org/html/rfc3986#appendix-A
 *
 * @since v.0.6.9
 */
[[nodiscard]]
inline auto
unreserved_symbol_p()
{ __builtin_trap() /* STUB: not implemented */; }

//
// sub_delims_predicate_t
//
/*!
 * @brief A preducate for symbol_producer_template that checks that
 * a symbol is sub-delims symbol from RCF3986.
 *
 * See: https://tools.ietf.org/html/rfc3986#appendix-A
 *
 * @since v.0.6.9
 */
struct sub_delims_predicate_t
{
	[[nodiscard]]
	bool
	operator()( const char actual ) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// sub_delims_symbol_producer
//
/*!
 * @brief A factory for producer that extracts sub-delims symbols.
 *
 * See: https://tools.ietf.org/html/rfc3986#appendix-A
 *
 * @since v.0.6.9
 */
[[nodiscard]]
inline auto
sub_delims_symbol_p()
{ __builtin_trap() /* STUB: not implemented */; }

//
// ipv4_address_producer
//
/*!
 * @brief A factory for producer of IPv4address value.
 *
 * Produces `std::string`.
 *
 * Uses the following grammar (see https://tools.ietf.org/html/rfc3986#appendix-A):
@verbatim
IPv4address   = dec-octet "." dec-octet "." dec-octet "." dec-octet

dec-octet     = DIGIT                 ; 0-9
              / %x31-39 DIGIT         ; 10-99
              / "1" 2DIGIT            ; 100-199
              / "2" %x30-34 DIGIT     ; 200-249
              / "25" %x30-35          ; 250-255
@endverbatim
 *
 * @since v.0.6.9
 */
[[nodiscard]]
inline auto
ipv4_address_p()
{ __builtin_trap() /* STUB: not implemented */; }

//FIXME: maybe this should be a part of easy_parser?
#if 0
struct debug_printer : public ep_impl::clause_tag
{
	std::string m_tag;

	debug_printer( std::string v ) noexcept : m_tag{ std::move(v) } { __builtin_trap() /* STUB: not implemented */; }

	template< typename Target_Type >
	[[nodiscard]]
	std::optional< parse_error_t >
	try_process( ep_impl::source_t & from, Target_Type & /*target*/ )
	{ __builtin_trap() /* STUB: not implemented */; }
};
#endif

//
// ipv6_address_producer
//
/*!
 * @brief A factory for producer of ipv6_address value.
 *
 * Produces `std::string`.
 *
 * Uses the following grammar (see https://tools.ietf.org/html/rfc3986#appendix-A):
@verbatim
   IPv6address   =                            6( h16 ":" ) ls32
                 /                       "::" 5( h16 ":" ) ls32
                 / [               h16 ] "::" 4( h16 ":" ) ls32
                 / [ *1( h16 ":" ) h16 ] "::" 3( h16 ":" ) ls32
                 / [ *2( h16 ":" ) h16 ] "::" 2( h16 ":" ) ls32
                 / [ *3( h16 ":" ) h16 ] "::"    h16 ":"   ls32
                 / [ *4( h16 ":" ) h16 ] "::"              ls32
                 / [ *5( h16 ":" ) h16 ] "::"              h16
                 / [ *6( h16 ":" ) h16 ] "::"

   h16           = 1*4HEXDIG
   ls32          = ( h16 ":" h16 ) / IPv4address
@endverbatim
 *
 * @since v.0.6.9
 */
[[nodiscard]]
inline auto
ipv6_address_p()
{ __builtin_trap() /* STUB: not implemented */; }

//
// reg_name_producer
//
/*!
 * @brief A factory for producer of reg-name value.
 *
 * Produces `std::string`.
 *
 * @note
 * reg-name is defined in RFC3986 as:
@verbatim
reg-name      = *( unreserved / pct-encoded / sub-delims )
@endverbatim
 * but this producer uses more strict grammar (because empty reg-name
 * in Host HTTP-field has no sense):
@verbatim
reg-name      = 1*( unreserved / pct-encoded / sub-delims )
@endverbatim
 *
 * @since v.0.6.9
 */
[[nodiscard]]
inline auto
reg_name_p()
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace host_details */

//
// raw_host_value_t
//
/*!
 * @brief Tools for working with the raw value of Host HTTP-field.
 *
 * This struct represents parsed value of HTTP-field Host with out
 * advanced processing of parsed value (like decoding percent-encoded
 * symbols into UTF-8 byte sequences and transforming string representation
 * of IP addresses into internal form).
 *
 * See https://tools.ietf.org/html/rfc3986#appendix-A.
 *
 * @note
 * Value of 'host' is converted to lower case.
 *
 * @since v.0.6.9
 */
struct raw_host_value_t
{
	struct reg_name_t
	{
		std::string v;

		reg_name_t() = default;
		explicit reg_name_t( std::string val ) noexcept : v{ std::move(val) } { __builtin_trap() /* STUB: not implemented */; }

		friend bool
		operator==( const reg_name_t & a, const reg_name_t & b ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		friend bool
		operator!=( const reg_name_t & a, const reg_name_t & b ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		friend bool
		operator<( const reg_name_t & a, const reg_name_t & b ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		[[nodiscard]]
		static reg_name_t
		from_string( std::string v ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }
	};

	struct ipv4_address_t
	{
		std::string v;

		ipv4_address_t() = default;
		explicit ipv4_address_t( std::string val ) noexcept : v{ std::move(val) } { __builtin_trap() /* STUB: not implemented */; }

		friend bool
		operator==( const ipv4_address_t & a, const ipv4_address_t & b ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		friend bool
		operator!=( const ipv4_address_t & a, const ipv4_address_t & b ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		friend bool
		operator<( const ipv4_address_t & a, const ipv4_address_t & b ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		[[nodiscard]]
		static ipv4_address_t
		from_string( std::string v ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }
	};

	struct ipv6_address_t
	{
		std::string v;

		ipv6_address_t() = default;
		explicit ipv6_address_t( std::string val ) noexcept : v{ std::move(val) } { __builtin_trap() /* STUB: not implemented */; }

		friend bool
		operator==( const ipv6_address_t & a, const ipv6_address_t & b ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		friend bool
		operator!=( const ipv6_address_t & a, const ipv6_address_t & b ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		friend bool
		operator<( const ipv6_address_t & a, const ipv6_address_t & b ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		[[nodiscard]]
		static ipv6_address_t
		from_string( std::string v ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }
	};

	using host_value_t = std::variant< reg_name_t, ipv4_address_t, ipv6_address_t >;

	host_value_t host;

	//! Optional port value.
	/*!
	 * Will be empty if there is no 'port' in the value of Host HTTP-field.
	 */
	std::optional<std::uint16_t> port;

	/*!
	 * @brief A factory function for a parser of Host value.
	 *
	 * @since v.0.6.9
	 */
	[[nodiscard]]
	static auto
	make_parser()
	{ __builtin_trap() /* STUB: not implemented */; }

	/*!
	 * @brief An attempt to parse Host HTTP-field.
	 *
	 * @since v.0.6.9
	 */
	[[nodiscard]]
	static expected_t< raw_host_value_t, restinio::easy_parser::parse_error_t >
	try_parse( string_view_t what )
	{ __builtin_trap() /* STUB: not implemented */; }
};

inline std::ostream &
operator<<( std::ostream & to, const raw_host_value_t & rhv )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace http_field_parsers */

} /* namespace restinio */

