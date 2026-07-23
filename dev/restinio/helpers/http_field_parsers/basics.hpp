/*
 * RESTinio
 */

/*!
 * @file
 * @brief Utilities for parsing values of http-fields
 *
 * @since v.0.6.1
 */

#pragma once

#include <restinio/impl/string_caseless_compare.hpp>

#include <restinio/helpers/easy_parser.hpp>

#include <restinio/expected.hpp>

#include <algorithm>

namespace restinio
{

namespace http_field_parsers
{

using namespace restinio::easy_parser;

namespace meta = restinio::utils::metaprogramming;

namespace qvalue_details
{

//! A type to hold a qvalue.
using underlying_uint_t = std::uint_least16_t;

//! The maximal allowed value for a qvalue.
constexpr underlying_uint_t maximum = 1000u;
//! The minimal allowed value for a qvalue.
constexpr underlying_uint_t zero = 0u;

// A part of workaround for problem with static constexpr members
// detected after release of v.0.6.1.
enum class extremum_min_t { v };
enum class extremum_max_t { v };

//! A helper wrapper to indicate that value is already checked and
//! shouldn't be checked again.
class trusted
{
	const underlying_uint_t m_value;

public :
	explicit constexpr
	trusted( underlying_uint_t value ) noexcept : m_value{ value } { }

	constexpr auto get() const noexcept { return {}; }
};

//! A helper wrapper to indicate that value hasn't been checked yet
//! and should be checked in the constructor of qvalue.
class untrusted
{
	underlying_uint_t m_value;

public :
	explicit
	untrusted( underlying_uint_t value ) : m_value{ value }
	{ __builtin_trap() /* STUB: not implemented */; }

	auto get() const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace qvalue_details */

//
// qvalue_t
//
/*!
 * @brief A class for holding the parsed value of qvalue from RFC7231. 
 *
 * An important note: qvalue in RFC7231 is defined as a number with
 * fractional point. This number can have no more that three digits
 * after a point. And the non-factional part can only be 0 or 1. If
 * non-frational part is 1 then fractional part can only be 0. It means
 * that qvalue can be in the range [0.000, 1.000].
 *
 * To simplify work with qvalue RESTinio holds qvalue as a small integer
 * in the range [0, 1000] where 0 corresponds to 0.000 and 1000 corresponds
 * to 1.000. In means, for example, that value 0.05 will be represented and 50,
 * and the value 0.001 will be represented as 1, and the value 0.901 will
 * be represented as 901.
 *
 * The integer representation of qvalue can be obtained via as_uint()
 * method.
 *
 * Method as_string() returns std::string with number with fractional
 * part inside. It means:
 * @code
 * assert("1.000" == qvalue_t{qvalue_t::maximum}.as_string());
 * assert("0.901" == qvalue_t{qvalue_t::untrusted{901}}.as_string());
 * @endcode
 * Such representation is also used in `operator<<` for std::ostream.
 *
 * Instances of qvalue_t can be compared, operations `==`, `!=`, `<` and `<=`
 * are supported.
 *
 * There are two ways to construct a new qvalue object.
 *
 * The first and recommended way is intended for cases when the source
 * value for a new qvalue object isn't known at the compile-time and
 * produced somehow at the run-time. It's the usage of qvalue_t::untrusted
 * wrapper:
 * @code
 * qvalue_t weight{qvalue_t::untrusted{config.default_weigh() * 10}};
 * @endcode
 * In that case the value of `untrusted` will be checked in
 * qvalue_t::untrusted's constructor and an exception will be thrown if that
 * value isn't in [0, 1000] range.
 *
 * The second way is intended to be used with compile-time constants:
 * @code
 * qvalue_t weight{qvalue_t::trusted{250}};
 * @endcode
 * In the case of `trusted` the value is not checked in qvalue_t's
 * constructor. Therefore that way should be used with additional care.
 *
 * @since v.0.6.1
 */
class qvalue_t
{
public :
	//! The type of underlying small integer.
	using underlying_uint_t = qvalue_details::underlying_uint_t;
	//! The type that doesn't check a value to be used for qvalue.
	using trusted = qvalue_details::trusted;
	//! The type that checks a value to be used for qvalue. 
	using untrusted = qvalue_details::untrusted;

	//! The indicator that tells that new qvalue object should have
	//! the maximal allowed value.
	static constexpr qvalue_details::extremum_max_t maximum =
			qvalue_details::extremum_max_t::v;
	//! The indicator that tells that new qvalue object should have
	//! the minimal allowed value.
	static constexpr qvalue_details::extremum_min_t zero =
			qvalue_details::extremum_min_t::v;

private :
	// Note: with the terminal 0-symbol.
	using underlying_char_array_t = std::array<char, 6>;

	underlying_uint_t m_value{};

	underlying_char_array_t
	make_char_array() const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

public :

	constexpr qvalue_t() = default;

	qvalue_t( untrusted val ) noexcept
		:	m_value{ val.get() }
	{ __builtin_trap() /* STUB: not implemented */; }

	constexpr qvalue_t( trusted val ) noexcept
		:	m_value{ val.get() }
	{ }

	constexpr qvalue_t( qvalue_details::extremum_min_t ) noexcept
		:	m_value{ qvalue_details::zero }
	{ }

	constexpr qvalue_t( qvalue_details::extremum_max_t ) noexcept
		:	m_value{ qvalue_details::maximum }
	{ }

	constexpr auto as_uint() const noexcept { return {}; }

	auto as_string() const
	{ __builtin_trap() /* STUB: not implemented */; }

	friend std::ostream &
	operator<<( std::ostream & to, const qvalue_t & what )
	{ __builtin_trap() /* STUB: not implemented */; }
};

[[nodiscard]]
inline bool
operator==( const qvalue_t & a, const qvalue_t & b ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

[[nodiscard]]
inline bool
operator!=( const qvalue_t & a, const qvalue_t & b ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

[[nodiscard]]
inline bool
operator<( const qvalue_t & a, const qvalue_t & b ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

[[nodiscard]]
inline bool
operator<=( const qvalue_t & a, const qvalue_t & b ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

namespace impl
{

using namespace restinio::easy_parser::impl;

//
// is_alpha
//
/*!
 * @brief Is a character an ALPHA?
 *
 * See: https://tools.ietf.org/html/rfc5234#appendix-B.1
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline constexpr bool
is_alpha( const char ch ) noexcept
{ return {}; }

//
// is_alpha_predicate_t
//
/*!
 * @brief A preducate for symbol_producer_template that checks that
 * a symbol is an alpha.
 *
 * @since v.0.6.2
 */
struct is_alpha_predicate_t
{
	[[nodiscard]]
	bool
	operator()( const char actual ) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// is_alphanum_predicate_t
//
/*!
 * @brief A preducate for symbol_producer_template that checks that
 * a symbol is an alpha or numeric.
 *
 * @since v.0.6.2
 */
struct is_alphanum_predicate_t
{
	[[nodiscard]]
	bool
	operator()( const char actual ) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// is_vchar
//
/*!
 * @brief Is a character a VCHAR?
 *
 * See: https://tools.ietf.org/html/rfc5234#appendix-B.1
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline constexpr bool
is_vchar( const char ch ) noexcept
{ return {}; }

//
// is_vchar_predicate_t
//
/*!
 * @brief A preducate for symbol_producer_template that checks that
 * a symbol is a VCHAR.
 *
 * @since v.0.6.2
 */
struct is_vchar_predicate_t
{
	[[nodiscard]]
	bool
	operator()( const char actual ) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// is_obs_text
//
/*!
 * @brief Is a character an obs_text?
 *
 * See: https://tools.ietf.org/html/rfc7230 
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline constexpr bool
is_obs_text( const char ch ) noexcept
{ return {}; }

//
// is_qdtext
//
/*!
 * @brief Is a character a qdtext?
 *
 * See: https://tools.ietf.org/html/rfc7230 
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline constexpr bool
is_qdtext( const char ch ) noexcept
{ return {}; }

//
// is_ctext
//
/*!
 * @brief Is a character a ctext?
 *
 * See: https://tools.ietf.org/html/rfc7230 
 *
 * @since v.0.6.4
 */
[[nodiscard]]
inline constexpr bool
is_ctext( const char ch ) noexcept
{ return {}; }

//
// is_ctext_predicate_t
//
/*!
 * @brief A preducate for symbol_producer_template that checks that
 * a symbol is a ctext.
 *
 * @since v.0.6.4
 */
struct is_ctext_predicate_t
{
	[[nodiscard]]
	bool
	operator()( const char actual ) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// is_token_char_predicate_t
//
/*!
 * @brief A predicate for symbol_producer_template that checks that
 * a symbol can be used inside a token.
 */
struct is_token_char_predicate_t
{
	[[nodiscard]]
	static constexpr bool
	is_token_char( const char ch ) noexcept
	{ return {}; }

	[[nodiscard]]
	bool
	operator()( const char actual ) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// ows_producer_t
//
/*!
 * @brief A producer for OWS.
 *
 * If an OWS found in the input stream it produces non-empty
 * std::optional<char> with SP as the value.
 *
 * See: https://tools.ietf.org/html/rfc7230
 *
 * @since v.0.6.1
 */
class ows_producer_t : public producer_tag< std::optional<char> >
{
public :
	[[nodiscard]]
	expected_t< result_type, parse_error_t >
	try_parse(
		source_t & from ) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// token_producer_t
//
/*!
 * @brief A producer for token.
 *
 * If a token is found in the input stream it produces std::string
 * with the value of that token.
 *
 * See: https://tools.ietf.org/html/rfc7230
 *
 * @since v.0.6.1
 */
class token_producer_t : public producer_tag< std::string >
{
	[[nodiscard]]
	static std::optional< parse_error_t >
	try_parse_value( source_t & from, std::string & accumulator )
	{ __builtin_trap() /* STUB: not implemented */; }

	[[nodiscard]]
	static constexpr bool
	is_token_char( const char ch ) noexcept
	{ return {}; }

public :
	[[nodiscard]]
	expected_t< result_type, parse_error_t >
	try_parse( source_t & from ) const
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// quoted_string_producer_t
//
/*!
 * @brief A producer for quoted_string.
 *
 * If a quoted_string is found in the input stream it produces std::string
 * with the value of that token.
 *
 * See: https://tools.ietf.org/html/rfc7230
 *
 * @since v.0.6.1
 */
class quoted_string_producer_t : public producer_tag< std::string >
{
	[[nodiscard]]
	static std::optional< parse_error_t >
	try_parse_value( source_t & from, std::string & accumulator )
	{ __builtin_trap() /* STUB: not implemented */; }

public :
	[[nodiscard]]
	expected_t< result_type, parse_error_t >
	try_parse( source_t & from ) const
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// quoted_pair_producer_t
//
/*!
 * @brief A producer for quoted_pair.
 *
 * If a quoted_pair is found in the input stream it produces char
 * with the value of that token.
 *
 * See: https://tools.ietf.org/html/rfc7230
 *
 * @since v.0.6.4
 */
class quoted_pair_producer_t : public producer_tag< char >
{
public :
	[[nodiscard]]
	expected_t< result_type, parse_error_t >
	try_parse( source_t & from ) const
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// comment_producer_t
//
/*!
 * @brief A producer for comment.
 *
 * If a comment is found in the input stream it produces std::string
 * with the value of that token.
 *
 * Comment is defined that way:
@verbatim
comment        = "(" *( ctext / quoted-pair / comment ) ")"
ctext          = HTAB / SP / %x21-27 / %x2A-5B / %x5D-7E / obs-text
quoted-pair    = "\" ( HTAB / SP / VCHAR / obs-text )
@endverbatim
 *
 * See: https://tools.ietf.org/html/rfc7230
 *
 * @since v.0.6.4
 */
class comment_producer_t : public producer_tag< std::string >
{
public :
	[[nodiscard]]
	expected_t< result_type, parse_error_t >
	try_parse( source_t & from ) const; // NOTE: implementation below.
};

} /* namespace impl */

//
// alpha_symbol_producer
//
/*!
 * @brief A factory for producer of ALPHA symbols.
 *
 * Usage example:
 * @code
	produce<std::string>(
		repeat(1, 20, alpha_symbol_p() >> to_container());
 * @endcode
 *
 * @since v.0.6.2
 */
[[nodiscard]]
inline auto
alpha_symbol_p()
{ __builtin_trap() /* STUB: not implemented */; }

//
// alphanum_symbol_producer
//
/*!
 * @brief A factory for producer of symbol that an ALPHA or DIGIT.
 *
 * Usage example:
 * @code
	produce<std::string>(
		repeat(1, 20, alphanum_symbol_p() >> to_container());
 * @endcode
 *
 * @since v.0.6.2
 */
[[nodiscard]]
inline auto
alphanum_symbol_p()
{ __builtin_trap() /* STUB: not implemented */; }

//
// vchar_symbol_producer
//
/*!
 * @brief A factory for producer of VCHAR symbols.
 *
 * Usage example:
 * @code
	produce<std::string>(
		repeat(1, 20, vchar_symbol_p() >> to_container());
 * @endcode
 *
 * @since v.0.6.2
 */
[[nodiscard]]
inline auto
vchar_symbol_p()
{ __builtin_trap() /* STUB: not implemented */; }

//
// ctext_symbol_producer
//
/*!
 * @brief A factory for producer of ctext symbols.
 *
 * Usage example:
 * @code
	produce<std::string>(
		repeat(1, 20, ctext_symbol_p() >> to_container());
 * @endcode
 *
 * @since v.0.6.4
 */
[[nodiscard]]
inline auto
ctext_symbol_p()
{ __builtin_trap() /* STUB: not implemented */; }

//
// comment_producer
//
/*!
 * @brief A factory for producer of comment token.
 *
 * Usage example:
 * @code
	produce<std::string>(
		alternatives(
			token_p() >> as_result(),
			comment_p() >> as_result()
		)
	);
 * @endcode
 *
 * @since v.0.6.4
 */
[[nodiscard]]
inline auto
comment_p()
{ __builtin_trap() /* STUB: not implemented */; }

//
// ows_producer
//
/*!
 * @brief A factory function to create an ows_producer.
 *
 * Usage example:
 * @code
 * produce<std::string>(
 * 	ows_p() >> skip(),
 * 	symbol('v'),
 * 	symbol('='),
 * 	ows_p() >> skip(),
 * 	token_p() >> as_result()
 * );
 * @endcode
 *
 * @note
 * Factory function ows() can be used instead of expression `ows_p() >> skip()`.
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline auto
ows_p() noexcept { __builtin_trap() /* STUB: not implemented */; }

//
// ows
//
/*!
 * @brief A factory function to create an OWS clause.
 *
 * This clause handles an optional sequence of spaces in the input stream and 
 * skips the value of that sequence.
 *
 * Usage example:
 * @code
 * produce<std::string>(
 * 	ows(),
 * 	symbol('v'),
 * 	symbol('='),
 * 	ows(),
 * 	token_p() >> as_result()
 * );
 * @endcode
 * This expression corresponds the following rule:
   @verbatim
   T := OWS 'v' '=' OWS token
   @endverbatim
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline auto
ows() noexcept { __builtin_trap() /* STUB: not implemented */; }

//
// token_symbol_producer
//
/*!
 * @brief A factory for producer of symbols than can be used in tokens.
 *
 * Usage example:
 * @code
	produce<std::string>(
		repeat(1, 20, token_symbol_p() >> to_container());
 * @endcode
 *
 * @since v.0.6.9
 */
[[nodiscard]]
inline auto
token_symbol_p() noexcept
{ __builtin_trap() /* STUB: not implemented */; }

//
// token_producer
//
/*!
 * @brief A factory function to create a token_producer.
 *
 * Usage example:
 * @code
 * using parameter = std::pair<std::string, std::string>;
 * produce<parameter>(
 * 	ows(),
 * 	token_p() >> &parameter::first,
 * 	symbol('='),
 * 	ows(),
 * 	token_p() >> &parameter::second
 * );
 * @endcode
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline auto
token_p() noexcept { __builtin_trap() /* STUB: not implemented */; }

//
// quoted_string_producer
//
/*!
 * @brief A factory function to create a quoted_string_producer.
 *
 * Usage example:
 * @code
 * using parameter = std::pair<std::string, std::string>;
 * produce<parameter>(
 * 	ows(),
 * 	token_p() >> &parameter::first,
 * 	symbol('='),
 * 	ows(),
 * 	alternatives(
 * 		token_p() >> &parameter::second,
 * 		quoted_string_p() >> &parameter::second
 * 	)
 * );
 * @endcode
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline auto
quoted_string_p() noexcept
{ __builtin_trap() /* STUB: not implemented */; }

//
// quoted_pair_producer
//
/*!
 * @brief A factory function to create a quoted_pair_producer.
 *
 * Usage example:
 * @code
 * produce<std::string>(
 * 	repeat(1, N,
 * 		alternatives(
 * 			ctext_symbol_p() >> to_container(),
 * 			quoted_pair_p() >> to_container()
 * 	)
 * );
 * @endcode
 *
 * @since v.0.6.4
 */
[[nodiscard]]
inline auto
quoted_pair_p() noexcept
{ __builtin_trap() /* STUB: not implemented */; }

//
// expected_token_p
//
/*!
 * @brief A factory function to create a producer that expect a
 * token with specific value.
 *
 * If the expected token is successfully parsed then boolean value
 * is produced.
 *
 * Usage example:
 * @code
 * enum class compression { zlib, bz2, xz };
 * produce<compression>(
 * 	expected_token_p("compression") >> skip(),
 * 	ows(),
 * 	symbol('='),
 * 	ows(),
 * 	alternatives(
 * 		expected_token_p("zlib") >> just_result(compression::zlib),
 * 		expected_token_p("bz2") >> just_result(compression::bz2),
 * 		expected_token_p("xz") >> just_result(compression::xz)
 * 	)
 * );
 * @endcode
 *
 * @since v.0.6.9
 */
[[nodiscard]]
inline auto
expected_token_p( string_view_t token )
{ __builtin_trap() /* STUB: not implemented */; }

//
// expected_caseless_token_p
//
/*!
 * @brief A factory function to create a producer that expect a
 * token with specific value.
 *
 * This processer uses case-insensitive comparison.
 *
 * If the expected token is successfully parsed then boolean value
 * is produced.
 *
 * Usage example:
 * @code
 * enum class compression { zlib, bz2, xz };
 * produce<compression>(
 * 	caseless_expected_token_p("Compression") >> skip(),
 * 	ows(),
 * 	symbol('='),
 * 	ows(),
 * 	alternatives(
 * 		caseless_expected_token_p("ZLib") >> just_result(compression::zlib),
 * 		caseless_expected_token_p("BZ2") >> just_result(compression::bz2),
 * 		caseless_expected_token_p("xz") >> just_result(compression::xz)
 * 	)
 * );
 * @endcode
 *
 * @since v.0.6.9
 */
[[nodiscard]]
inline auto
expected_caseless_token_p( string_view_t token )
{ __builtin_trap() /* STUB: not implemented */; }

namespace impl
{

//
// comment_producer_t implementation
//
[[nodiscard]]
inline expected_t< comment_producer_t::result_type, parse_error_t >
comment_producer_t::try_parse( source_t & from ) const
{ __builtin_trap() /* STUB: not implemented */; }

//
// qvalue_producer_t
//
/*!
 * @brief An implementation of producer of qvalue.
 *
 * Handles the following rule:
   @verbatim
   qvalue = ( "0" [ "." 0*3DIGIT ] )
          / ( "1" [ "." 0*3("0") ] )
   @endverbatim
 * and produces an instance of qvalue_t.
 *
 * See: https://tools.ietf.org/html/rfc7231
 *
 * @since v.0.6.1
 */
class qvalue_producer_t
	:	public producer_tag< qvalue_t >
{
	// This type has to be used as type parameter for produce().
	struct zero_initialized_unit_t
	{
		qvalue_t::underlying_uint_t m_value{0u};
	};

	//! A helper class to be used to accumulate actual integer
	//! while when the next digit is extracted from the input stream.
	class digit_consumer_t : public consumer_tag
	{
		const qvalue_t::underlying_uint_t m_multiplier;
	
	public :
		constexpr digit_consumer_t( qvalue_t::underlying_uint_t m )
			:	m_multiplier{ m }
		{ }
	
		void
		consume( zero_initialized_unit_t & dest, char && digit )
		{ __builtin_trap() /* STUB: not implemented */; }
	};

public :
	[[nodiscard]]
	expected_t< result_type, parse_error_t >
	try_parse( source_t & from ) const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace impl */

//
// qvalue_producer
//
/*!
 * @brief A factory function to create a qvalue_producer.
 *
 * Usage example:
 * @code
 * produce<qvalue_t>(
 * 	alternatives(symbol('r'), symbol('R')),
 * 	symbol('='),
 * 	qvalue_p() >> as_result()
 * );
 * @endcode
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline auto
qvalue_p() noexcept
{ __builtin_trap() /* STUB: not implemented */; }

//
// weight_producer
//
/*!
 * @brief A factory function to create a producer for weight parameter.
 *
 * Returns a producer that handles the following rules:
   @verbatim
   weight = OWS ';' OWS ('q' / 'Q') '=' qvalue

   qvalue = ( "0" [ "." 0*3DIGIT ] )
          / ( "1" [ "." 0*3("0") ] )
   @endverbatim
 *
 * See: https://tools.ietf.org/html/rfc7231
 *
 * That producer produces a value of type qvalue_t.
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline auto
weight_p() noexcept
{ __builtin_trap() /* STUB: not implemented */; }

namespace impl
{

//
// non_empty_comma_separated_list_producer_t
//
/*!
 * @brief A template for a producer that handles non-empty list of
 * comma-separated values.
 *
 * That producer handles the following rule:
@verbatim
1#element => *( "," OWS ) element *( OWS "," [ OWS element ] )
@endverbatim
 *
 * See: https://tools.ietf.org/html/rfc7230
 * (section "7. ABNF List Extension: #rule")
 *
 * @tparam Container the type of container to be produced.
 *
 * @tparam Element_Producer the type of the producer of a single item.
 * 
 * @since v.0.6.1
 */
template<
	typename Container,
	typename Element_Producer >
class non_empty_comma_separated_list_producer_t
	: public producer_tag< Container >
{
	static_assert( impl::is_producer_v<Element_Producer>,
			"Element_Producer should be a value producer type" );

	Element_Producer m_element;

public :
	using typename producer_tag< Container >::result_type;

	non_empty_comma_separated_list_producer_t(
		Element_Producer && element )
		:	m_element{ std::move(element) }
	{ __builtin_trap() /* STUB: not implemented */; }

	[[nodiscard]]
	expected_t< result_type, parse_error_t >
	try_parse( source_t & from )
	{ __builtin_trap() /* STUB: not implemented */; }
};

//
// maybe_empty_comma_separated_list_producer_t
//
/*!
 * @brief A template for a producer that handles possibly empty list of
 * comma-separated values.
 *
 * That producer handles the following rule:
@verbatim
#element => [ ( "," / element ) *( OWS "," [ OWS element ] ) ]
@endverbatim
 *
 * See: https://tools.ietf.org/html/rfc7230
 * (section "7. ABNF List Extension: #rule")
 *
 * @tparam Container the type of container to be produced.
 *
 * @tparam Element_Producer the type of the producer of a single item.
 * 
 * @since v.0.6.1
 */
template<
	typename Container,
	typename Element_Producer >
class maybe_empty_comma_separated_list_producer_t
	:	public producer_tag< Container >
{
	static_assert( impl::is_producer_v<Element_Producer>,
			"Element_Producer should be a value producer type" );

	Element_Producer m_element;

public :
	using typename producer_tag< Container >::result_type;

	maybe_empty_comma_separated_list_producer_t(
		Element_Producer && element )
		:	m_element{ std::move(element) }
	{ __builtin_trap() /* STUB: not implemented */; }

	[[nodiscard]]
	expected_t< result_type, parse_error_t >
	try_parse( source_t & from )
	{ __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace impl */

//
// non_empty_comma_separated_list_producer
//
/*!
 * @brief A factory for a producer that handles non-empty list of
 * comma-separated values.
 *
 * That producer handles the following rule:
@verbatim
1#element => *( "," OWS ) element *( OWS "," [ OWS element ] )
@endverbatim
 *
 * See: https://tools.ietf.org/html/rfc7230
 * (section "7. ABNF List Extension: #rule")
 *
 * Usage example:
 * @code
	auto parse = produce< byte_ranges_data >(
			make_bytes_prefix_parser(),
			non_empty_comma_separated_list_p< std::vector< byte_range > >(
					make_byte_range_parser()
			) >> &byte_ranges_data::ranges
	);
 * @endcode
 *
 * @tparam Container the type of container to be produced.
 *
 * @tparam Element_Producer the type of the producer of a single item.
 * 
 * @since v.0.6.1
 */
template<
	typename Container,
	typename Element_Producer >
[[nodiscard]]
auto
non_empty_comma_separated_list_p( Element_Producer element )
{ __builtin_trap() /* STUB: not implemented */; }

//
// maybe_empty_comma_separated_list_producer
//
/*!
 * @brief A factory for a producer that handles possibly empty list of
 * comma-separated values.
 *
 * That producer handles the following rule:
@verbatim
#element => [ ( "," / element ) *( OWS "," [ OWS element ] ) ]
@endverbatim
 *
 * See: https://tools.ietf.org/html/rfc7230
 * (section "7. ABNF List Extension: #rule")
 *
 * Usage example:
 * @code
	auto parse = produce< byte_ranges_data >(
			make_bytes_prefix_parser(),
			maybe_empty_comma_separated_list_p< std::vector< byte_range > >(
					make_byte_range_parser()
			) >> &byte_ranges_data::ranges
	);
 * @endcode
 *
 * @tparam Container the type of container to be produced.
 *
 * @tparam Element_Producer the type of the producer of a single item.
 * 
 * @since v.0.6.1
 */
template<
	typename Container,
	typename Element_Producer >
[[nodiscard]]
auto
maybe_empty_comma_separated_list_p( Element_Producer element )
{ __builtin_trap() /* STUB: not implemented */; }

//
// parameter_with_mandatory_value_t
//
/*!
 * @brief A type that describes a parameter with mandatory value.
 *
 * @since v.0.6.1
 */
using parameter_with_mandatory_value_t = std::pair< std::string, std::string >;

//
// parameter_with_mandatory_value_container_t
//
/*!
 * @brief A type of container for parameters with mandatory values.
 *
 * @since v.0.6.1
 */
using parameter_with_mandatory_value_container_t =
		std::vector< parameter_with_mandatory_value_t >;

//
// not_found_t
//
/*!
 * @brief An empty type to be used as indicator of negative search result.
 *
 * @since v.0.6.1
 */
struct not_found_t {};

//
// find_first
//
/*!
 * @brief A helper function to find the first occurence of a parameter
 * with the specified value.
 *
 * @note
 * The caseless (case-insentive) search is used. It means that
 * search with value "charset" will returns items "CharSet", "charset",
 * "CHARSET" and so on.
 *
 * Usage example:
 * @code
 * const auto charset = find_first(content_type_params, "charset");
 * if(charset) {
 * 	... // Handle the value of charset parameter.
 * }
 * @endcode
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline expected_t< string_view_t, not_found_t >
find_first(
	const parameter_with_mandatory_value_container_t & where,
	string_view_t what )
{ __builtin_trap() /* STUB: not implemented */; }

namespace impl
{

namespace params_with_value_producer_details
{

//
// make_parser
//
/*!
 * @brief Helper function that creates an instance of producer
 * of parameter_with_mandatory_value_container.
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline auto
make_parser()
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace params_with_value_producer_details */

//
// params_with_value_producer_t
//
/*!
 * @brief A type of producer that produces instances of
 * parameter_with_mandatory_value_container.
 *
 * @since v.0.6.1
 */
class params_with_value_producer_t
	:	public producer_tag< parameter_with_mandatory_value_container_t >
{
	using actual_producer_t = std::decay_t<
			decltype(params_with_value_producer_details::make_parser()) >;

	actual_producer_t m_producer{
			params_with_value_producer_details::make_parser() };

public :
	params_with_value_producer_t() = default;

	[[nodiscard]]
	auto
	try_parse( source_t & from )
	{ __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace impl */

//
// params_with_value_producer
//
/*!
 * @brief A factory of producer of parameter_with_mandatory_value_container.
 *
 * Creates a produces that handles the following rule:
@verbatim
T := *( OWS ';' OWS token '=' OWS (token / quoted_string))
@endverbatim
 *
 * Usage example:
 * @code
 * struct my_field {
 * 	std::string value;
 * 	parameter_with_mandatory_value_container_t params;
 * };
 * produce<my_field>(
 * 	token_p() >> to_lower() >> &my_field::value,
 * 	params_with_value_p() >> &my_field::params
 * );
 * @endcode
 *
 * @note
 * Parameters names are converted to lower case. Parameters' values
 * are not changed and stored as they are.
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline impl::params_with_value_producer_t
params_with_value_p() { __builtin_trap() /* STUB: not implemented */; }

//
// parameter_with_optional_value_t
//
/*!
 * @brief A type that describes a parameter with optional value.
 *
 * @since v.0.6.1
 */
using parameter_with_optional_value_t =
		std::pair< std::string, std::optional<std::string> >;

//
// parameter_with_optional_value_container_t
//
/*!
 * @brief A type of container for parameters with optional values.
 *
 * @since v.0.6.1
 */
using parameter_with_optional_value_container_t =
		std::vector< parameter_with_optional_value_t >;

//
// find_first
//
/*!
 * @brief A helper function to find the first occurence of a parameter
 * with the specified value.
 *
 * @note
 * The caseless (case-insentive) search is used. It means that
 * search with value "charset" will returns items "CharSet", "charset",
 * "CHARSET" and so on.
 *
 * Usage example:
 * @code
 * const auto max_age = find_first(cache_control_params, "max-age");
 * if(max_age) {
 * 	if(*max_age) {
 * 		... // Handle the value of max-age parameter.
 * 	}
 * 	else {
 * 		... // Handle the case where max-age specified but without a value.
 * 	}
 * }
 * @endcode
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline expected_t< std::optional<string_view_t>, not_found_t >
find_first(
	const parameter_with_optional_value_container_t & where,
	string_view_t what )
{ __builtin_trap() /* STUB: not implemented */; }

namespace impl
{

namespace params_with_opt_value_producer_details
{

//
// make_parser
//
/*!
 * @brief Helper function that creates an instance of producer
 * of parameter_with_optional_value_container.
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline auto
make_parser()
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace params_with_opt_value_producer_details */

//
// params_with_opt_value_producer_t
//
/*!
 * @brief A type of producer that produces instances of
 * parameter_with_optional_value_container.
 *
 * @since v.0.6.1
 */
class params_with_opt_value_producer_t
	:	public producer_tag< parameter_with_optional_value_container_t >
{
	using actual_producer_t = std::decay_t<
			decltype(params_with_opt_value_producer_details::make_parser()) >;

	actual_producer_t m_producer{
			params_with_opt_value_producer_details::make_parser() };

public :
	params_with_opt_value_producer_t() = default;

	[[nodiscard]]
	auto
	try_parse( source_t & from )
	{ __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace impl */

//
// params_with_opt_value_producer
//
/*!
 * @brief A factory of producer of parameter_with_optional_value_container.
 *
 * Creates a produces that handles the following rule:
@verbatim
T := *( OWS ';' OWS token ['=' OWS (token / quoted_string)] )
@endverbatim
 *
 * Usage example:
 * @code
 * struct my_field {
 * 	std::string value;
 * 	parameter_with_optional_value_container_t params;
 * };
 * produce<my_field>(
 * 	token_p() >> to_lower() >> &my_field::value,
 * 	params_with_opt_value_p() >> &my_field::params
 * );
 * @endcode
 *
 * @note
 * Parameters names are converted to lower case. Parameters' values
 * are not changed and stored as they are.
 *
 * @since v.0.6.1
 */
[[nodiscard]]
inline impl::params_with_opt_value_producer_t
params_with_opt_value_p() { __builtin_trap() /* STUB: not implemented */; }

} /* namespace http_field_parser */

} /* namespace restinio */

