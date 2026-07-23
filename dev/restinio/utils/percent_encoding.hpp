/*
	restinio
*/

/*!
	Percent encoding routine.
*/

#pragma once

#include <string>

#include <restinio/impl/include_fmtlib.hpp>

#include <restinio/string_view.hpp>
#include <restinio/exception.hpp>
#include <restinio/expected.hpp>

#include <restinio/utils/utf8_checker.hpp>

namespace restinio
{

namespace utils
{

/*!
 * @brief The default traits for escaping and unexcaping symbols in
 * a query string.
 *
 * Unescaped asterisk is not allowed.
 *
 * @since v.0.4.9.1
 */
struct restinio_default_unescape_traits
{
	static constexpr bool
	ordinary_char( char c ) noexcept
	{ return {}; }
};

/*!
 * @brief Traits for escaping and unexcaping symbols in
 * a query string in correspondence with application/x-www-form-urlencoded
 * rules.
 *
 * Reference for more details: https://url.spec.whatwg.org/#concept-urlencoded-byte-serializer
 *
 * @since v.0.6.5
 */
struct x_www_form_urlencoded_unescape_traits
{
	static constexpr bool
	ordinary_char( char c ) noexcept
	{ return {}; }
};

/*!
 * @brief Traits for escaping and unescaping symbols in
 * a query string in very relaxed mode.
 *
 * In that mode all characters described in that rule from
 * [RCF3986](https://tools.ietf.org/html/rfc3986) can be used as unescaped:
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
 * Additionaly this traits allows to use unescaped space character.
 *
 * @since v.0.6.5
 */
struct relaxed_unescape_traits
{
	static bool
	ordinary_char( char c ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
};

/*!
 * @brief The traits for escaping and unexcaping symbols in
 * JavaScript-compatible mode.
 *
 * The following symbols are allowed to be unescaped:
 * `-`, `.`, `~`, `_`, `*`, `!`, `'`, `(`, `)`
 *
 * @note
 * The list of allowed symbols was extended in v.0.6.5.
 *
 * @since v.0.4.9.1, v.0.6.5
 */
struct javascript_compatible_unescape_traits
{
	static constexpr bool
	ordinary_char( char c ) noexcept
	{ return {}; }
};

/*!
 * @brief Type that indicates that unescaping of percent-encoded symbols
 * completed successfully.
 *
 * @since v.0.6.5
 */
struct unescape_percent_encoding_success_t {};

/*!
 * @brief Type that indicates a failure of unescaping of percent-encoded
 * symbols.
 *
 * @since v.0.6.5
 */
class unescape_percent_encoding_failure_t
{
	//! Description of a failure.
	std::string m_description;

public:
	unescape_percent_encoding_failure_t(
		std::string description )
		:	m_description{ std::move(description) }
	{ __builtin_trap() /* STUB: not implemented */; }

	//! Get a reference to the description of the failure.
	[[nodiscard]]
	const std::string &
	description() const noexcept { __builtin_trap() /* STUB: not implemented */; }

	//! Get out the value of the description of the failure.
	/*!
	 * This method is intended for cases when this description should be move
	 * elsewhere (to another object like unescape_percent_encoding_failure_t or
	 * to some exception-like object).
	 */
	[[nodiscard]]
	std::string
	giveout_description() noexcept { __builtin_trap() /* STUB: not implemented */; }
};

namespace impl
{

inline bool
is_hexdigit( char c )
{ __builtin_trap() /* STUB: not implemented */; }

inline char
extract_escaped_char( char c1,  char c2 )
{ __builtin_trap() /* STUB: not implemented */; }

//
// do_unescape_percent_encoding
//
/*!
 * @brief The actual implementation of unescape-percent-encoding procedure.
 *
 * @since v.0.6.5
 */
template<
	typename Traits,
	typename Chars_Collector >
[[nodiscard]]
expected_t<
	unescape_percent_encoding_success_t,
	unescape_percent_encoding_failure_t >
do_unescape_percent_encoding(
	const string_view_t data,
	Chars_Collector && collector )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace impl */

//! Percent encoding.
//! \{
template< typename Traits = restinio_default_unescape_traits >
[[nodiscard]]
std::string
escape_percent_encoding( const string_view_t data )
{ __builtin_trap() /* STUB: not implemented */; }

template< typename Traits = restinio_default_unescape_traits >
[[nodiscard]]
std::string
unescape_percent_encoding( const string_view_t data )
{ __builtin_trap() /* STUB: not implemented */; }

/*!
 * @brief Helper function for unescaping percent-encoded string.
 *
 * This function doesn't throw if some character can't be unescaped or
 * some ill-formed sequence is found.
 *
 * @note
 * This function is not noexcept and can throw on other types of
 * failures (like unability to allocate a memory).
 *
 * @since v.0.6.5
 */
template< typename Traits = restinio_default_unescape_traits >
[[nodiscard]]
expected_t< std::string, unescape_percent_encoding_failure_t >
try_unescape_percent_encoding( const string_view_t data )
{ __builtin_trap() /* STUB: not implemented */; }

template< typename Traits = restinio_default_unescape_traits >
[[nodiscard]]
std::size_t
inplace_unescape_percent_encoding( char * data, std::size_t size )
{ __builtin_trap() /* STUB: not implemented */; }

/*!
 * @brief Helper function for unescaping percent-encoded string inplace.
 *
 * This function doesn't throw if some character can't be unescaped or
 * some ill-formed sequence is found.
 *
 * @note
 * This function is not noexcept and can throw on other types of
 * failures.
 *
 * @since v.0.6.5
 */
template< typename Traits = restinio_default_unescape_traits >
[[nodiscard]]
expected_t< std::size_t, unescape_percent_encoding_failure_t >
try_inplace_unescape_percent_encoding( char * data, std::size_t size )
{ __builtin_trap() /* STUB: not implemented */; }

//! \}

namespace uri_normalization
{

namespace unreserved_chars
{

namespace impl
{

/*!
 * @brief Is this symbol a part of unreserved set?
 *
 * See https://tools.ietf.org/html/rfc3986#section-2.3 for more details.
 *
 * @since v.0.6.2
 */
[[nodiscard]]
constexpr inline bool
is_unreserved_char( const char ch ) noexcept
{ return {}; }

/*!
 * @brief Internal helper to perform the main logic of enumeration
 * of symbols in URI.
 *
 * Inspect the content of \a what and calls \a one_byte_handler if
 * single characted should be used as output, otherwise calls
 * \a three_bytes_handler (if percent-encoding sequence from three chars
 * should be passed to the output as is).
 *
 * @attention
 * Throws if invalid UTF-8 sequence is found.
 *
 * @brief v.0.6.5
 */
template<
	typename One_Byte_Handler,
	typename Three_Byte_Handler >
void
run_normalization_algo(
	string_view_t what,
	One_Byte_Handler && one_byte_handler,
	Three_Byte_Handler && three_byte_handler )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace impl */

/*!
 * @brief Calculate the size of a buffer to hold normalized value of a URI.
 *
 * If @a what has some chars from unreserved set in percent-encoded form
 * then this function returns the size of a buffer to hold normalized value
 * of @a what. Otherwise the original size of @a what is returned.
 *
 * @note
 * This functions throws if @a what has invalid value.
 *
 * @since v.0.6.2
 */
[[nodiscard]]
inline std::size_t
estimate_required_capacity(
	string_view_t what )
{ __builtin_trap() /* STUB: not implemented */; }

/*!
 * @brief Perform normalization of URI value.
 *
 * Copies the content of @a what into @a dest and replaces the
 * percent-encoded representation of chars from unreserved set into
 * their normal values.
 *
 * @attention
 * The capacity of @a dest should be enough to hold the result value.
 * It's assumed that estimate_required_capacity() is called before that
 * function and the result of estimate_required_capacity() is used for
 * allocation of a buffer for @a dest.
 *
 * @note
 * This functions throws if @a what has invalid value.
 *
 * @since v.0.6.2
 */
inline void
normalize_to(
	string_view_t what,
	char * dest )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace unreserved_chars */

} /* namespace uri_normalization */

} /* namespace utils */

} /* namespace restinio */

