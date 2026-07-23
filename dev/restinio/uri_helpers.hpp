/*
	restinio
*/

/*!
	escape functions.
*/

#pragma once

#include <restinio/impl/include_fmtlib.hpp>

#include <restinio/exception.hpp>
#include <restinio/utils/percent_encoding.hpp>

#include <optional>
#include <string>
#include <unordered_map>

namespace restinio
{

namespace impl
{

inline const char *
modified_memchr( int chr , const char * from, const char * to )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace impl */

//
// query_string_params_t
//

//! Parameters container for query strings parameters.
class query_string_params_t final
{
	public:
		using parameters_container_t = std::vector< std::pair< string_view_t, string_view_t > >;

		//! Constructor for the case when query string empty of
		//! contains a set of key-value pairs.
		query_string_params_t(
			std::unique_ptr< char[] > data_buffer,
			parameters_container_t parameters )
			:	m_data_buffer{ std::move( data_buffer ) }
			,	m_parameters{ std::move( parameters ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Constructor for the case when query string contains only tag
		//! (web beacon).
		query_string_params_t(
			std::unique_ptr< char[] > data_buffer,
			std::optional< string_view_t > tag )
			:	m_data_buffer{ std::move( data_buffer ) }
			,	m_tag{ tag }
		{ __builtin_trap() /* STUB: not implemented */; }

		query_string_params_t( query_string_params_t && ) = default;
		query_string_params_t & operator = ( query_string_params_t && ) = default;

		query_string_params_t( const query_string_params_t & ) = delete;
		query_string_params_t & operator = ( const query_string_params_t & ) = delete;

		//! Get parameter.
		string_view_t
		operator [] ( string_view_t key ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Check parameter.
		bool
		has( string_view_t key ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get the value of a parameter if it exists.
		//! @since v.0.4.4
		std::optional< string_view_t >
		get_param( string_view_t key ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get the size of parameters.
		auto size() const noexcept { __builtin_trap() /* STUB: not implemented */; }

		//! Is there any parameters?
		//! @since v.0.4.8
		bool empty() const noexcept { __builtin_trap() /* STUB: not implemented */; }

		//! @name Iterate parameters.
		//! @{
		parameters_container_t::const_iterator
		begin() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		parameters_container_t::const_iterator
		end() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }
		//! @}

		//! Get the tag (web beacon) part.
		/*!
			A value of "tag" (also known as web beacon) is available only
			if URI looks like that:
			\verbatim
			http://example.com/resource?value
			\endverbatim
			In that case tag will contain `value`. For URI with different
			formats tag() will return empty optional.

			@since v.0.4.9
		*/
		auto tag() const noexcept { __builtin_trap() /* STUB: not implemented */; }

	private:
		parameters_container_t::const_iterator
		find_parameter( string_view_t key ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		parameters_container_t::const_reference
		find_parameter_with_check( string_view_t key ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Shared buffer for string_view of named parameterts names.
		std::unique_ptr< char[] > m_data_buffer;
		parameters_container_t m_parameters;

		//! Tag (or web beacon) part.
		/*! @since v.0.4.9 */
		std::optional< string_view_t > m_tag;
};

//! Cast query string parameter to a given type.
template < typename Value_Type >
Value_Type
get( const query_string_params_t & params, string_view_t key )
{ __builtin_trap() /* STUB: not implemented */; }

namespace parse_query_traits
{

namespace details
{

/*!
 * @brief Helper class to be reused in implementation of query-string
 * parsing traits.
 *
 * Implements `find_next_separator` method that recongnizes `&` and
 * `;` as `name=value` separators.
 *
 * @since v.0.6.5
 */
struct ampersand_and_semicolon_as_separators
{
	static string_view_t::size_type
	find_next_separator(
		string_view_t where,
		string_view_t::size_type start_from ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

/*!
 * @brief Helper class to be reused in implementation of query-string
 * parsing traits.
 *
 * Implements `find_next_separator` method that recongnizes only `&`
 * `name=value` separator.
 *
 * @since v.0.6.5
 */
struct ampersand_only_as_separators
{
	static string_view_t::size_type
	find_next_separator(
		string_view_t where,
		string_view_t::size_type start_from ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace details */

/*!
 * @brief Traits for the default RESTinio parser for query string.
 *
 * The default RESTinio parser prohibit usage of unexcaped asterisk.
 *
 * @note
 * This traits type is used by default. It means that a call:
 * @code
 * auto result = restinio::parse_query<restinio::parse_query_traits::restinio_defaults>("name=value");
 * @endcode
 * is equivalent to:
 * @code
 * auto result = restinio::parse_query("name=value");
 * @endcode
 *
 * @since v.0.4.9.1
 */
struct restinio_defaults
	:	public restinio::utils::restinio_default_unescape_traits
	,	public details::ampersand_and_semicolon_as_separators
{};

/*!
 * @brief Traits for parsing a query string in JavaScript-compatible mode.
 *
 * In that mode several non-percent-encoded characters are allowed:
 * `-`, `.`, `~`, `_`, `*`, `!`, `'`, `(`, `)`
 *
 * Usage example:
 * @code
 * auto result = restinio::parse_query<restinio::parse_query_traits::javascript_compatible>("name=A*");
 * @endcode
 *
 * @since v.0.4.9.1
 */
struct javascript_compatible
	:	public restinio::utils::javascript_compatible_unescape_traits
	,	public details::ampersand_and_semicolon_as_separators
{};

/*!
 * @brief Traits for parsing a query string in
 * application/x-www-form-urlencoded mode.
 *
 * In that mode:
 *
 * - `name=value` pairs can be concatenated only by `&`;
 * - the following characters can only be used unescaped: `*` (0x2A), `-`
 *   (0x2D), `.` (0x2E), `_` (0x5F), `0`..`9` (0x30..0x39), `A`..`Z`
 *   (0x41..0x5A), `a`..`z` (0x61..0x7A);
 * - space character (0x20) should be replaced by + (0x2B);
 * - *all other characters should be represented as percent-encoded*.
 *
 * Reference for more details: https://url.spec.whatwg.org/#concept-urlencoded-byte-serializer
 *
 * Usage example:
 * @code
 * auto result = restinio::parse_query<restinio::parse_query_traits::x_www_form_urlencoded>("name=A*");
 * @endcode
 *
 * @since v.0.6.5
 */
struct x_www_form_urlencoded
	:	public restinio::utils::x_www_form_urlencoded_unescape_traits
	,	public details::ampersand_only_as_separators
{};

/*!
 * @brief Traits for parsing a query string in a very relaxed mode.
 *
 * In that mode all characters described in that rule from
 * [RCF3986](https://tools.ietf.org/html/rfc3986) can be used as unexcaped:
@verbatim
query         = *( pchar / "/" / "?" )
pchar         = unreserved / pct-encoded / sub-delims / ":" / "@"
unreserved    = ALPHA / DIGIT / "-" / "." / "_" / "~"
reserved      = gen-delims / sub-delims
gen-delims    = ":" / "/" / "?" / "#" / "[" / "]" / "@"
sub-delims    = "!" / "$" / "&" / "'" / "(" / ")"
                 / "*" / "+" / "," / ";" / "="
@endverbatim
 *
 * Additionaly this traits allows to use unexcaped space character.
 *
 * Note that despite that fact that symbols like `#`, `+`, `=` and `&` can be
 * used in non-percent-encoded form they play special role and are interpreted
 * special way. So such symbols should be percent-encoded if they are used as
 * part of name or value in query string.
 *
 * Only ampersand (`&`) can be used as `name=value` pairs separator.
 *
 * Usage example:
 * @code
 * auto result = restinio::parse_query<restinio::parse_query_traits::relaxed>("a=(&b=)&c=[&d=]&e=!&f=,&g=;");
 * @endcode
 *
 * @since v.0.6.5
 */
struct relaxed
	:	public restinio::utils::relaxed_unescape_traits
	,	public details::ampersand_only_as_separators
{};

} /* namespace parse_query_traits */

/*!
 * @brief Type that indicates a failure of an attempt of query-string parsing.
 *
 * @since v.0.6.5
 */
class parse_query_failure_t
{
	//! Description of a failure.
	std::string m_description;

public:
	parse_query_failure_t( std::string description )
		:	m_description{ std::move(description) }
	{ __builtin_trap() /* STUB: not implemented */; }
	parse_query_failure_t(
		utils::unescape_percent_encoding_failure_t && failure )
		:	m_description{ failure.giveout_description() }
	{ __builtin_trap() /* STUB: not implemented */; }

	//! Get a reference to the description of the failure.
	[[nodiscard]]
	const std::string &
	description() const noexcept { __builtin_trap() /* STUB: not implemented */; }

	//! Get out the value of the description of the failure.
	/*!
	 * This method is intended for cases when this description should be move
	 * elsewhere (to another object like parse_query_failure_t or to some
	 * exception-like object).
	 */
	[[nodiscard]]
	std::string
	giveout_description() noexcept { __builtin_trap() /* STUB: not implemented */; }
};

/*!
 * @brief Helper function for parsing query string.
 *
 * Unlike parse_query() function the try_parse_query() doesn't throw if
 * some unsupported character sequence is found.
 *
 * @note
 * Parsing traits should be specified explicitly.
 *
 * Usage example:
 * @code
 * auto result = restinio::try_parse_query<
 * 		restinio::parse_query_traits::javascript_compatible>("name=A*&flags=!");
 * if(!result) {
 * 	std::cerr << "Unable to parse query-string: " << result.error().description() << std::endl;
 * }
 * else {
 * 	const restinio::query_string_params_t & params = *result;
 * 	...
 * }
 * @endcode
 *
 * @attention
 * This function is not noexcept and can throw on other types of
 * failures (like unability to allocate a memory).
 *
 * @since v.0.6.5
 */
template< typename Parse_Traits >
[[nodiscard]]
expected_t< query_string_params_t, parse_query_failure_t >
try_parse_query(
	//! Query part of the request target.
	string_view_t original_query_string )
{ __builtin_trap() /* STUB: not implemented */; }

//! Parse query key-value parts.
/*!
	Since v.0.4.9 this function correctly handles the following cases:

	- presence of tag (web beacon) in URI. For example, when URI looks like
	`http://example.com/resource?tag`. In that case value of the tag (web
	beacon) can be obtained via query_string_params_t::tag() method.
   References: [web beacon](https://en.wikipedia.org/wiki/Web_beacon) and
	[query-string-tracking](https://en.wikipedia.org/wiki/Query_string#Tracking);
	- usage of `;` instead of `&` as parameter separator.

	Since v.0.4.9.1 this function can be parametrized by parser traits. For
	example:
	@code
	auto result = restinio::parse_query<restinio::parse_query_traits::javascript_compatible>("name=A*");
	@endcode
*/
template< typename Parse_Traits = parse_query_traits::restinio_defaults >
[[nodiscard]]
query_string_params_t
parse_query(
	//! Query part of the request target.
	string_view_t original_query_string )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace restinio */
