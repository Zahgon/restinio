/*
	restinio
*/

/*!
	helpers for http communication.
*/

#pragma once

#include <restinio/impl/include_fmtlib.hpp>

#include <restinio/impl/string_caseless_compare.hpp>

#include <restinio/exception.hpp>
#include <restinio/string_view.hpp>
#include <restinio/common_types.hpp>

#include <llhttp.h>

#include <iosfwd>
#include <ostream>
#include <string>
#include <vector>
#include <algorithm>
#include <optional>

namespace restinio
{


// Adopted header fields
// (https://www.iana.org/assignments/message-headers/message-headers.xml#perm-headers).
// Fields `Connection` and `Content-Length` are specieal cases, thus they are excluded from the list.
#define RESTINIO_HTTP_FIELDS_MAP( RESTINIO_GEN ) \
	RESTINIO_GEN( a_im,                         A-IM )                        \
	RESTINIO_GEN( accept,                       Accept )                      \
	RESTINIO_GEN( accept_additions,             Accept-Additions )            \
	RESTINIO_GEN( accept_charset,               Accept-Charset )              \
	RESTINIO_GEN( accept_datetime,              Accept-Datetime )             \
	RESTINIO_GEN( accept_encoding,              Accept-Encoding )             \
	RESTINIO_GEN( accept_features,              Accept-Features )             \
	RESTINIO_GEN( accept_language,              Accept-Language )             \
	RESTINIO_GEN( accept_patch,                 Accept-Patch )                \
	RESTINIO_GEN( accept_post,                  Accept-Post )                 \
	RESTINIO_GEN( accept_ranges,                Accept-Ranges )               \
	RESTINIO_GEN( age,                          Age )                         \
	RESTINIO_GEN( allow,                        Allow )                       \
	RESTINIO_GEN( alpn,                         ALPN )                        \
	RESTINIO_GEN( alt_svc,                      Alt-Svc )                     \
	RESTINIO_GEN( alt_used,                     Alt-Used )                    \
	RESTINIO_GEN( alternates,                   Alternates )                  \
	RESTINIO_GEN( apply_to_redirect_ref,        Apply-To-Redirect-Ref )       \
	RESTINIO_GEN( authentication_control,       Authentication-Control )      \
	RESTINIO_GEN( authentication_info,          Authentication-Info )         \
	RESTINIO_GEN( authorization,                Authorization )               \
	RESTINIO_GEN( c_ext,                        C-Ext )                       \
	RESTINIO_GEN( c_man,                        C-Man )                       \
	RESTINIO_GEN( c_opt,                        C-Opt )                       \
	RESTINIO_GEN( c_pep,                        C-PEP )                       \
	RESTINIO_GEN( c_pep_info,                   C-PEP-Info )                  \
	RESTINIO_GEN( cache_control,                Cache-Control )               \
	RESTINIO_GEN( caldav_timezones,             CalDAV-Timezones )            \
	RESTINIO_GEN( close,                        Close )                       \
	RESTINIO_GEN( content_base,                 Content-Base )                \
	RESTINIO_GEN( content_disposition,          Content-Disposition )         \
	RESTINIO_GEN( content_encoding,             Content-Encoding )            \
	RESTINIO_GEN( content_id,                   Content-ID )                  \
	RESTINIO_GEN( content_language,             Content-Language )            \
	RESTINIO_GEN( content_location,             Content-Location )            \
	RESTINIO_GEN( content_md5,                  Content-MD5 )                 \
	RESTINIO_GEN( content_range,                Content-Range )               \
	RESTINIO_GEN( content_script_type,          Content-Script-Type )         \
	RESTINIO_GEN( content_style_type,           Content-Style-Type )          \
	RESTINIO_GEN( content_type,                 Content-Type )                \
	RESTINIO_GEN( content_version,              Content-Version )             \
	RESTINIO_GEN( cookie,                       Cookie )                      \
	RESTINIO_GEN( cookie2,                      Cookie2 )                     \
	RESTINIO_GEN( dasl,                         DASL )                        \
	RESTINIO_GEN( dav,                          DAV )                         \
	RESTINIO_GEN( date,                         Date )                        \
	RESTINIO_GEN( default_style,                Default-Style )               \
	RESTINIO_GEN( delta_base,                   Delta-Base )                  \
	RESTINIO_GEN( depth,                        Depth )                       \
	RESTINIO_GEN( derived_from,                 Derived-From )                \
	RESTINIO_GEN( destination,                  Destination )                 \
	RESTINIO_GEN( differential_id,              Differential-ID )             \
	RESTINIO_GEN( digest,                       Digest )                      \
	RESTINIO_GEN( etag,                         ETag )                        \
	RESTINIO_GEN( expect,                       Expect )                      \
	RESTINIO_GEN( expires,                      Expires )                     \
	RESTINIO_GEN( ext,                          Ext )                         \
	RESTINIO_GEN( forwarded,                    Forwarded )                   \
	RESTINIO_GEN( from,                         From )                        \
	RESTINIO_GEN( getprofile,                   GetProfile )                  \
	RESTINIO_GEN( hobareg,                      Hobareg )                     \
	RESTINIO_GEN( host,                         Host )                        \
	RESTINIO_GEN( http2_settings,               HTTP2-Settings )              \
	RESTINIO_GEN( im,                           IM )                          \
	RESTINIO_GEN( if_,                          If )                          \
	RESTINIO_GEN( if_match,                     If-Match )                    \
	RESTINIO_GEN( if_modified_since,            If-Modified-Since )           \
	RESTINIO_GEN( if_none_match,                If-None-Match )               \
	RESTINIO_GEN( if_range,                     If-Range )                    \
	RESTINIO_GEN( if_schedule_tag_match,        If-Schedule-Tag-Match )       \
	RESTINIO_GEN( if_unmodified_since,          If-Unmodified-Since )         \
	RESTINIO_GEN( keep_alive,                   Keep-Alive )                  \
	RESTINIO_GEN( label,                        Label )                       \
	RESTINIO_GEN( last_modified,                Last-Modified )               \
	RESTINIO_GEN( link,                         Link )                        \
	RESTINIO_GEN( location,                     Location )                    \
	RESTINIO_GEN( lock_token,                   Lock-Token )                  \
	RESTINIO_GEN( man,                          Man )                         \
	RESTINIO_GEN( max_forwards,                 Max-Forwards )                \
	RESTINIO_GEN( memento_datetime,             Memento-Datetime )            \
	RESTINIO_GEN( meter,                        Meter )                       \
	RESTINIO_GEN( mime_version,                 MIME-Version )                \
	RESTINIO_GEN( negotiate,                    Negotiate )                   \
	RESTINIO_GEN( opt,                          Opt )                         \
	RESTINIO_GEN( optional_www_authenticate,    Optional-WWW-Authenticate )   \
	RESTINIO_GEN( ordering_type,                Ordering-Type )               \
	RESTINIO_GEN( origin,                       Origin )                      \
	RESTINIO_GEN( overwrite,                    Overwrite )                   \
	RESTINIO_GEN( p3p,                          P3P )                         \
	RESTINIO_GEN( pep,                          PEP )                         \
	RESTINIO_GEN( pics_label,                   PICS-Label )                  \
	RESTINIO_GEN( pep_info,                     Pep-Info )                    \
	RESTINIO_GEN( position,                     Position )                    \
	RESTINIO_GEN( pragma,                       Pragma )                      \
	RESTINIO_GEN( prefer,                       Prefer )                      \
	RESTINIO_GEN( preference_applied,           Preference-Applied )          \
	RESTINIO_GEN( profileobject,                ProfileObject )               \
	RESTINIO_GEN( protocol,                     Protocol )                    \
	RESTINIO_GEN( protocol_info,                Protocol-Info )               \
	RESTINIO_GEN( protocol_query,               Protocol-Query )              \
	RESTINIO_GEN( protocol_request,             Protocol-Request )            \
	RESTINIO_GEN( proxy_authenticate,           Proxy-Authenticate )          \
	RESTINIO_GEN( proxy_authentication_info,    Proxy-Authentication-Info )   \
	RESTINIO_GEN( proxy_authorization,          Proxy-Authorization )         \
	RESTINIO_GEN( proxy_features,               Proxy-Features )              \
	RESTINIO_GEN( proxy_instruction,            Proxy-Instruction )           \
	RESTINIO_GEN( public_,                      Public )                      \
	RESTINIO_GEN( public_key_pins,              Public-Key-Pins )             \
	RESTINIO_GEN( public_key_pins_report_only,  Public-Key-Pins-Report-Only ) \
	RESTINIO_GEN( range,                        Range )                       \
	RESTINIO_GEN( redirect_ref,                 Redirect-Ref )                \
	RESTINIO_GEN( referer,                      Referer )                     \
	RESTINIO_GEN( retry_after,                  Retry-After )                 \
	RESTINIO_GEN( safe,                         Safe )                        \
	RESTINIO_GEN( schedule_reply,               Schedule-Reply )              \
	RESTINIO_GEN( schedule_tag,                 Schedule-Tag )                \
	RESTINIO_GEN( sec_websocket_accept,         Sec-WebSocket-Accept )        \
	RESTINIO_GEN( sec_websocket_extensions,     Sec-WebSocket-Extensions )    \
	RESTINIO_GEN( sec_websocket_key,            Sec-WebSocket-Key )           \
	RESTINIO_GEN( sec_websocket_protocol,       Sec-WebSocket-Protocol )      \
	RESTINIO_GEN( sec_websocket_version,        Sec-WebSocket-Version )       \
	RESTINIO_GEN( security_scheme,              Security-Scheme )             \
	RESTINIO_GEN( server,                       Server )                      \
	RESTINIO_GEN( set_cookie,                   Set-Cookie )                  \
	RESTINIO_GEN( set_cookie2,                  Set-Cookie2 )                 \
	RESTINIO_GEN( setprofile,                   SetProfile )                  \
	RESTINIO_GEN( slug,                         SLUG )                        \
	RESTINIO_GEN( soapaction,                   SoapAction )                  \
	RESTINIO_GEN( status_uri,                   Status-URI )                  \
	RESTINIO_GEN( strict_transport_security,    Strict-Transport-Security )   \
	RESTINIO_GEN( surrogate_capability,         Surrogate-Capability )        \
	RESTINIO_GEN( surrogate_control,            Surrogate-Control )           \
	RESTINIO_GEN( tcn,                          TCN )                         \
	RESTINIO_GEN( te,                           TE )                          \
	RESTINIO_GEN( timeout,                      Timeout )                     \
	RESTINIO_GEN( topic,                        Topic )                       \
	RESTINIO_GEN( trailer,                      Trailer )                     \
	RESTINIO_GEN( transfer_encoding,            Transfer-Encoding )           \
	RESTINIO_GEN( ttl,                          TTL )                         \
	RESTINIO_GEN( urgency,                      Urgency )                     \
	RESTINIO_GEN( uri,                          URI )                         \
	RESTINIO_GEN( upgrade,                      Upgrade )                     \
	RESTINIO_GEN( user_agent,                   User-Agent )                  \
	RESTINIO_GEN( variant_vary,                 Variant-Vary )                \
	RESTINIO_GEN( vary,                         Vary )                        \
	RESTINIO_GEN( via,                          Via )                         \
	RESTINIO_GEN( www_authenticate,             WWW-Authenticate )            \
	RESTINIO_GEN( want_digest,                  Want-Digest )                 \
	RESTINIO_GEN( warning,                      Warning )                     \
	RESTINIO_GEN( x_frame_options,              X-Frame-Options )             \
\
	RESTINIO_GEN( access_control,               Access-Control )              \
	RESTINIO_GEN( access_control_allow_credentials, Access-Control-Allow-Credentials ) \
	RESTINIO_GEN( access_control_allow_headers, Access-Control-Allow-Headers )\
	RESTINIO_GEN( access_control_allow_methods, Access-Control-Allow-Methods )\
	RESTINIO_GEN( access_control_allow_origin,  Access-Control-Allow-Origin ) \
	RESTINIO_GEN( access_control_max_age,       Access-Control-Max-Age )      \
	RESTINIO_GEN( access_control_request_method,    Access-Control-Request-Method )    \
	RESTINIO_GEN( access_control_request_headers,   Access-Control-Request-Headers )   \
	RESTINIO_GEN( compliance,                   Compliance )                  \
	RESTINIO_GEN( content_transfer_encoding,    Content-Transfer-Encoding )   \
	RESTINIO_GEN( cost,                         Cost )                        \
	RESTINIO_GEN( ediint_features,              EDIINT-Features )             \
	RESTINIO_GEN( message_id,                   Message-ID )                  \
	RESTINIO_GEN( method_check,                 Method-Check )                \
	RESTINIO_GEN( method_check_expires,         Method-Check-Expires )        \
	RESTINIO_GEN( non_compliance,               Non-Compliance )              \
	RESTINIO_GEN( optional,                     Optional )                    \
	RESTINIO_GEN( referer_root,                 Referer-Root )                \
	RESTINIO_GEN( resolution_hint,              Resolution-Hint )             \
	RESTINIO_GEN( resolver_location,            Resolver-Location )           \
	RESTINIO_GEN( subok,                        SubOK )                       \
	RESTINIO_GEN( subst,                        Subst )                       \
	RESTINIO_GEN( title,                        Title )                       \
	RESTINIO_GEN( ua_color,                     UA-Color )                    \
	RESTINIO_GEN( ua_media,                     UA-Media )                    \
	RESTINIO_GEN( ua_pixels,                    UA-Pixels )                   \
	RESTINIO_GEN( ua_resolution,                UA-Resolution )               \
	RESTINIO_GEN( ua_windowpixels,              UA-Windowpixels )             \
	RESTINIO_GEN( version,                      Version )                     \
	RESTINIO_GEN( x_device_accept,              X-Device-Accept )             \
	RESTINIO_GEN( x_device_accept_charset,      X-Device-Accept-Charset )     \
	RESTINIO_GEN( x_device_accept_encoding,     X-Device-Accept-Encoding )    \
	RESTINIO_GEN( x_device_accept_language,     X-Device-Accept-Language )    \
	RESTINIO_GEN( x_device_user_agent,          X-Device-User-Agent )
	// SPECIAL CASE: RESTINIO_GEN( connection,                   Connection )
	// SPECIAL CASE: RESTINIO_GEN( content_length,               Content-Length )

//
// http_field_t
//

//! C++ enum that repeats nodejs c-style enum.
/*!
	\note Fields `Connection` and `Content-Length` are specieal cases,
	thus they are not present in the list.
*/
enum class http_field_t : std::uint8_t //By now 152 + 34 + 1 items fits to uint8_t
{
#define RESTINIO_HTTP_FIELD_GEN( name, ignored ) name,
	RESTINIO_HTTP_FIELDS_MAP( RESTINIO_HTTP_FIELD_GEN )
#undef RESTINIO_HTTP_FIELD_GEN
	// Unspecified field.
	field_unspecified
};

//! Helper alies to omitt `_t` suffix.
using http_field = http_field_t;

//
// string_to_field()
//

//! Helper function to get method string name.
//! \{
inline http_field_t
string_to_field( string_view_t field ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

//
// field_to_string()
//

//! Helper sunction to get method string name.
inline const char *
field_to_string( http_field_t f ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

//
// http_header_field_t
//

//! A single header field.
/*!
	Fields m_name and m_field_id are kind of having the same meaning,
	and m_name field seems like can be omitted, but
	for the cases of custom header fields it is important to
	rely on the name only. And as the names of almoust all speified fields
	fits in SSO it doesn't involve much overhead on standard fields.
*/
class http_header_field_t
{
	public:
		http_header_field_t()
			:	m_field_id{ http_field_t::field_unspecified }
		{ __builtin_trap() /* STUB: not implemented */; }

		http_header_field_t(
			std::string name,
			std::string value )
			:	m_name{ std::move( name ) }
			,	m_value{ std::move( value ) }
			,	m_field_id{ string_to_field( m_name ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		http_header_field_t(
			string_view_t name,
			string_view_t value )
			:	m_name{ name.data(), name.size() }
			,	m_value{ value.data(), value.size() }
			,	m_field_id{ string_to_field( m_name ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		http_header_field_t(
			http_field_t field_id,
			std::string value )
			:	m_name{ field_to_string( field_id ) }
			,	m_value{ std::move( value ) }
			,	m_field_id{ field_id }
		{ __builtin_trap() /* STUB: not implemented */; }

		http_header_field_t(
			http_field_t field_id,
			string_view_t value )
			:	m_name{ field_to_string( field_id ) }
			,	m_value{ std::move( value ) }
			,	m_field_id{ field_id }
		{ __builtin_trap() /* STUB: not implemented */; }

		const std::string & name() const noexcept { __builtin_trap() /* STUB: not implemented */; }
		const std::string & value() const noexcept { __builtin_trap() /* STUB: not implemented */; }
		http_field_t field_id() const noexcept { __builtin_trap() /* STUB: not implemented */; }

		void
		name( std::string n )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		value( std::string v )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		append_value( string_view_t v )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		field_id( http_field_t field_id )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		std::string m_name;
		std::string m_value;
		http_field_t m_field_id;
};

// Make neccessary forward declarations.
class http_header_fields_t;
namespace impl
{

void
append_last_field_accessor( http_header_fields_t &, string_view_t );

} /* namespace impl */

#if !defined( RESTINIO_HEADER_FIELDS_DEFAULT_RESERVE_COUNT )
	#define RESTINIO_HEADER_FIELDS_DEFAULT_RESERVE_COUNT 4
#endif

//
// http_header_fields_t
//

//! Header fields map.
/*!
	This class holds a collection of header fields.

	There are 2 special cases for fields: `Connection` and `Content-Length`
	This cases are handled separetely from the rest of the fields.
	And as the implementation of http_header_fields_t doesn't
	have checks on each field manipulation checking whether
	field name is `Connection` or `Content-Length` it is important
	to use proper member functions in derived classes for manipulating them.

	@par Getting values of fields

	Since v.0.4.9 there are two groups of methods for accessing values of
	fields. The first group returns `std::string` (or references/pointers
	to `std::string`). This group includes the following methods: get_field(),
	get_field_or(), try_get_field().

	The second group returns `string_view_t` or `std::optional<string_view_t>`.
	This group includes the following methods: value_of() and opt_value_of().

	The first group was created in early versions of RESTinio and is present
	here for historical and compatibility reasons. They are not deprecated
	yet but they could be deprecated in newer versions of RESTinio.
	Because of that the usage of value_of() and opt_value_of() is more
	preferable.
*/
class http_header_fields_t
{
		friend void
		impl::append_last_field_accessor( http_header_fields_t &, string_view_t );

	public:
		using fields_container_t = std::vector< http_header_field_t >;

		//! Type of const_iterator for enumeration of fields.
		using const_iterator = fields_container_t::const_iterator;

		//! The result of handling yet another field value.
		/*!
		 * A value of that enumeration should be returned by a lambda-function
		 * passed to for_each_value_of() method.
		 *
		 * @since v.0.6.9
		 */
		enum class handling_result_t
		{
			//! Next value of field should be found and passed to the next
			//! invocation of handler.
			continue_enumeration,
			//! The loop on field values should be stopped.
			stop_enumeration
		};

		constexpr static handling_result_t continue_enumeration() noexcept
		{ return {}; }

		constexpr static handling_result_t stop_enumeration() noexcept
		{ return {}; }

		http_header_fields_t()
		{ __builtin_trap() /* STUB: not implemented */; }
		http_header_fields_t(const http_header_fields_t &) = default;
		http_header_fields_t(http_header_fields_t &&) = default;
		virtual ~http_header_fields_t() { __builtin_trap() /* STUB: not implemented */; }

		http_header_fields_t & operator=(const http_header_fields_t &) = default;
		http_header_fields_t & operator=(http_header_fields_t &&) = default;

		void
		swap_fields( http_header_fields_t & http_header_fields )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Check field by name.
		bool
		has_field( string_view_t field_name ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Check field by field-id.
		/*!
			\note If `field_id=http_field_t::field_unspecified`
			then function returns not more than just a fact
			whether there is at least one unspecified field.
		*/
		bool
		has_field( http_field_t field_id ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set header field via http_header_field_t.
		void
		set_field( http_header_field_t http_header_field )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set field with string pair.
		void
		set_field(
			std::string field_name,
			std::string field_value )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set field with id-value pair.
		/*!
			If `field_id=http_field_t::field_unspecified`
			then function does nothing.
		*/
		void
		set_field(
			http_field_t field_id,
			std::string field_value )
		{ __builtin_trap() /* STUB: not implemented */; }

		/*!
		 * @brief Add a field in the form of id-value pair.
		 *
		 * If `field_id=http_field_t::field_unspecified` then function
		 * does nothing.
		 *
		 * @note
		 * This method doesn't check the presence of the field.
		 * So it can be used for storing of several values of HTTP-field.
		 *
		 * @since v.0.6.9
		 */
		void
		add_field(
			http_field_t field_id,
			std::string field_value )
		{ __builtin_trap() /* STUB: not implemented */; }

		/*!
		 * @brief Add a field in the form of name-value pair.
		 *
		 * @note
		 * This method doesn't check the presence of the field.
		 * So it can be used for storing of several values of HTTP-field.
		 *
		 * @since v.0.6.9
		 */
		void
		add_field(
			std::string field_name,
			std::string field_value )
		{ __builtin_trap() /* STUB: not implemented */; }

		/*!
		 * @brief Add a field in the form of http_header_field object.
		 *
		 * @note
		 * This method doesn't check the presence of the field.
		 * So it can be used for storing of several values of HTTP-field.
		 *
		 * @since v.0.6.9
		 */
		void
		add_field( http_header_field_t http_header_field )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Append field with name.
		void
		append_field(
			string_view_t field_name,
			string_view_t field_value )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Append field with id.
		/*!
			If `field_id=http_field_t::field_unspecified`
			then function does nothing.
		*/
		void
		append_field(
			http_field_t field_id,
			string_view_t field_value )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get field by name.
		const std::string &
		get_field( string_view_t field_name ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Try to get the value of a field by field name.
		/*!
			@note
			Returns nullptr if the field is not found.

			Usage example:
			\code
			auto f = headers().try_get_field("Content-Type");
			if(f && *f == "text/plain")
				...
			\endcode
		*/
		nullable_pointer_t<const std::string>
		try_get_field( string_view_t field_name ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get field by id.
		const std::string &
		get_field( http_field_t field_id ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Try to get the value of a field by field ID.
		/*!
			@note
			Returns nullptr if the field is not found.

			Usage example:
			\code
			auto f = headers().try_get_field(restinio::http_field::content_type);
			if(f && *f == "text/plain")
				...
			\endcode
		*/
		nullable_pointer_t<const std::string>
		try_get_field( http_field_t field_id ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get field value by field name or default value if the field not found.
		/*!
			@note
			This method returns field value as a new std::string instance,
			not a const reference to std::string.
		*/
		std::string
		get_field_or(
			string_view_t field_name,
			string_view_t default_value ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get field value by field name or default value if the field not found.
		/*!
			@note
			This method returns field value as a new std::string instance,
			not a const reference to std::string.
		*/
		std::string
		get_field_or(
			string_view_t field_name,
			std::string && default_value ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get field by name or default value if the field not found.
		/*!
			This is just overload for get_field_or(string_view_t,string_view_t);
		*/
		auto
		get_field_or(
			string_view_t field_name,
			const char * default_value ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get field by name or default value if the field not found.
		/*!
			This is just overload for get_field_or(string_view_t,string_view_t);
		*/
		auto
		get_field_or(
			string_view_t field_name,
			const std::string & default_value ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get field by id or default value if the field not found.
		/*!
			@note
			This method returns field value as a new std::string instance,
			not a const reference to std::string.
		*/
		std::string
		get_field_or(
			http_field_t field_id,
			string_view_t default_value ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get field by id or default value if the field not found.
		/*!
			This is just overload for get_field_or(http_field_t,string_view_t);
		*/
		auto
		get_field_or(
			http_field_t field_id,
			const char * default_value ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get field by id or default value if the field not found.
		/*!
			This is just overload for get_field_or(http_field_t,string_view_t);
		*/
		auto
		get_field_or(
			http_field_t field_id,
			const std::string & default_value ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get field by id or default value if the field not found.
		/*!
			@note
			This method returns field value as a new std::string instance,
			not a const reference to std::string.
		*/
		std::string
		get_field_or(
			http_field_t field_id,
			std::string && default_value ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Remove field by name.
		/*!
		 * If there are several occurences of @a field_name only the first
		 * one will be removed.
		 *
		 * @note
		 * Since v.0.6.9 returns `true` if an occurence of a field
		 * with name @a field_name has been removed. The value `false`
		 * returned if there is no field with name @a field_name.
		 */
		bool
		remove_field( string_view_t field_name ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Remove field by id.
		/*!
		 * If there are several occurences of @a field_id only the first
		 * one will be removed.
		 *
		 * @note
		 * Since v.0.6.9 returns `true` if an occurence of a field
		 * with id @a field_id has been removed. The value `false`
		 * returned if there is no field with id @a field_id.
		 */
		bool
		remove_field( http_field_t field_id ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Remove all occurences of a field with specified name.
		/*!
		 * @return the count of removed occurences.
		 *
		 * @since v.0.6.9
		 */
		std::size_t
		remove_all_of( string_view_t field_name ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Remove all occurences of a field with specified id.
		/*!
		 * @return the count of removed occurences.
		 *
		 * @since v.0.6.9
		 */
		std::size_t
		remove_all_of( http_field_t field_id ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		/*!
		 * @name Getters of field value which return string_view.
		 * @{
		 */
		//! Get the value of a field or throw if the field not found.
		string_view_t
		value_of(
			//! Name of a field.
			string_view_t name ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get the value of a field or throw if the field not found.
		string_view_t
		value_of(
			//! ID of a field.
			http_field_t field_id ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get optional value of a field.
		/*!
			Doesn't throw exception if the field is not found. Empty optional
			will be returned instead.

			Usage example:
			\code
			auto f = headers().opt_value_of("Content-Type");
			if(f && *f == "text/plain")
				...
			\endcode
		*/
		std::optional< string_view_t >
		opt_value_of(
			//! Name of a field.
			string_view_t name ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get optional value of a field.
		/*!
			Doesn't throw exception if the field is not found. Empty optional
			will be returned instead.

			Usage example:
			\code
			auto f = headers().opt_value_of(restinio::http_field::content_type);
			if(f && *f == "text/plain")
				...
			\endcode
		*/
		std::optional< string_view_t >
		opt_value_of(
			//! ID of a field.
			http_field_t field_id ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }
		/*!
		 * @}
		 */

		//! Enumeration of fields.
		/*!
			Calls \a lambda for each field in the container.

			Lambda should have one of the following formats:
			\code
			void(const http_header_field_t &);
			void(http_header_field_t);
			\endcode

			This method is `noexcept` if \a lambda is `noexcept`.

			Usage example:
			\code
			headers().for_each_field( [](const auto & f) {
				std::cout << f.name() << ": " << f.value() << std::endl;
			} );
			\endcode
		*/
		template< typename Lambda >
		void
		for_each_field( Lambda && lambda ) const
				noexcept(noexcept(lambda(
						std::declval<const http_header_field_t &>())))
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Enumeration of each value of a field.
		/*!
		 * Calls @a lambda for each value of a field @a field_id.
		 *
		 * Lambda should has one of the following formats:
		 * @code
		 * restinio::http_header_fields_t::handling_result_t
		 * (const restinio::string_view_t &);
		 *
		 * restinio::http_header_fields_t::handling_result_t
		 * (restinio::string_view_t);
		 * @endcode
		 *
		 * @note
		 * The @a lambda can throw.
		 *
		 * @attention
		 * The content of this http_header_fields_t shouldn't be changed
		 * during the enumeration (it means that fields can't be removed and
		 * new fields can't be added).
		 *
		 * Usage example:
		 * @code
		 * headers().for_each_value_of(restinio::http_field_t::transfer_encoding,
		 * 		[](auto value) {
		 * 			std::cout << "encoding: " << value << std::endl;
		 * 			return restinio::http_header_fields_t::continue_enumeration();
		 * 		} );
		 * @endcode
		 */
		template< typename Lambda >
		void
		for_each_value_of(
			http_field_t field_id,
			Lambda && lambda ) const
				noexcept(noexcept(lambda(
						std::declval<const string_view_t &>())))
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Enumeration of each value of a field.
		/*!
		 * Calls @a lambda for each value of a field @a field_name.
		 *
		 * Lambda should has one of the following formats:
		 * @code
		 * restinio::http_header_fields_t::handling_result_t
		 * (const restinio::string_view_t &);
		 *
		 * restinio::http_header_fields_t::handling_result_t
		 * (restinio::string_view_t);
		 * @endcode
		 *
		 * @note
		 * The @a lambda can throw.
		 *
		 * @attention
		 * The content of this http_header_fields_t shouldn't be changed
		 * during the enumeration (it means that fields can't be removed and
		 * new fields can't be added).
		 *
		 * Usage example:
		 * @code
		 * headers().for_each_value_of("Transfer-Encoding",
		 * 		[](auto value) {
		 * 			std::cout << "encoding: " << value << std::endl;
		 * 			return restinio::http_header_fields_t::continue_enumeration();
		 * 		} );
		 * @endcode
		 */
		template< typename Lambda >
		void
		for_each_value_of(
			string_view_t field_name,
			Lambda && lambda ) const
				noexcept(noexcept(lambda(
						std::declval<const string_view_t &>())))
		{ __builtin_trap() /* STUB: not implemented */; }

		const_iterator
		begin() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		const_iterator
		end() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		auto fields_count() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		//! Appends last added field.
		/*!
			This is function is used by http-parser when
			field value is created by 2 separate
			invocation of on-header-field-value callback

			Function doesn't check if at least one field exists,
			so it is not in the public interface.
		*/
		void
		append_last_field( string_view_t field_value )
		{ __builtin_trap() /* STUB: not implemented */; }

		fields_container_t::iterator
		find( string_view_t field_name ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		fields_container_t::const_iterator
		cfind( string_view_t field_name ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		fields_container_t::iterator
		find( http_field_t field_id ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		fields_container_t::const_iterator
		cfind( http_field_t field_id ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		fields_container_t m_fields;
};

//
// http_connection_header_t
//

//! Values for conection header field.
enum class http_connection_header_t : std::uint8_t
{
	keep_alive,
	close,
	upgrade
};

//
// http_header_common_t
//

//! Req/Resp headers common data.
struct http_header_common_t
	:	public http_header_fields_t
{
	public:
		//! Http version.
		//! \{
		std::uint16_t
		http_major() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		http_major( std::uint16_t v ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		std::uint16_t
		http_minor() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		http_minor( std::uint16_t v ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }
		//! \}

		//! Length of body of an http-message.
		std::uint64_t
		content_length() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		content_length( std::uint64_t l ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		bool
		should_keep_alive() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		should_keep_alive( bool keep_alive ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get the value of 'connection' header field.
		http_connection_header_t
		connection() const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set the value of 'connection' header field.
		void
		connection( http_connection_header_t ch ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		//! Http version.
		//! \{
		std::uint16_t m_http_major{1};
		std::uint16_t m_http_minor{1};
		//! \}

		//! Length of body of an http-message.
		std::uint64_t m_content_length{ 0 };

		http_connection_header_t m_http_connection_header_field_value{ http_connection_header_t::close };
};

//! HTTP methods mapping with nodejs http methods
#define RESTINIO_HTTP_METHOD_MAP(RESTINIO_GEN)         \
	RESTINIO_GEN( http_method_delete,       HTTP_DELETE,       DELETE )       \
	RESTINIO_GEN( http_method_get,          HTTP_GET,          GET )          \
	RESTINIO_GEN( http_method_head,         HTTP_HEAD,         HEAD )         \
	RESTINIO_GEN( http_method_post,         HTTP_POST,         POST )         \
	RESTINIO_GEN( http_method_put,          HTTP_PUT,          PUT )          \
  /* pathological */                \
	RESTINIO_GEN( http_method_connect,      HTTP_CONNECT,      CONNECT )      \
	RESTINIO_GEN( http_method_options,      HTTP_OPTIONS,      OPTIONS )      \
	RESTINIO_GEN( http_method_trace,        HTTP_TRACE,        TRACE )        \
  /* WebDAV */                      \
	RESTINIO_GEN( http_method_copy,         HTTP_COPY,         COPY )         \
	RESTINIO_GEN( http_method_lock,         HTTP_LOCK,         LOCK )         \
	RESTINIO_GEN( http_method_mkcol,        HTTP_MKCOL,        MKCOL )        \
	RESTINIO_GEN( http_method_move,         HTTP_MOVE,         MOVE )         \
	RESTINIO_GEN( http_method_propfind,     HTTP_PROPFIND,     PROPFIND )     \
	RESTINIO_GEN( http_method_proppatch,    HTTP_PROPPATCH,    PROPPATCH )    \
	RESTINIO_GEN( http_method_search,       HTTP_SEARCH,       SEARCH )       \
	RESTINIO_GEN( http_method_unlock,       HTTP_UNLOCK,       UNLOCK )       \
	RESTINIO_GEN( http_method_bind,         HTTP_BIND,         BIND )         \
	RESTINIO_GEN( http_method_rebind,       HTTP_REBIND,       REBIND )       \
	RESTINIO_GEN( http_method_unbind,       HTTP_UNBIND,       UNBIND )       \
	RESTINIO_GEN( http_method_acl,          HTTP_ACL,          ACL )          \
  /* subversion */                  \
	RESTINIO_GEN( http_method_report,       HTTP_REPORT,       REPORT )       \
	RESTINIO_GEN( http_method_mkactivity,   HTTP_MKACTIVITY,   MKACTIVITY )   \
	RESTINIO_GEN( http_method_checkout,     HTTP_CHECKOUT,     CHECKOUT )     \
	RESTINIO_GEN( http_method_merge,        HTTP_MERGE,        MERGE )        \
  /* upnp */                        \
	RESTINIO_GEN( http_method_msearch,      HTTP_MSEARCH,      M-SEARCH)      \
	RESTINIO_GEN( http_method_notify,       HTTP_NOTIFY,       NOTIFY )       \
	RESTINIO_GEN( http_method_subscribe,    HTTP_SUBSCRIBE,    SUBSCRIBE )    \
	RESTINIO_GEN( http_method_unsubscribe,  HTTP_UNSUBSCRIBE,  UNSUBSCRIBE )  \
  /* RFC-5789 */                    \
	RESTINIO_GEN( http_method_patch,        HTTP_PATCH,        PATCH )        \
	RESTINIO_GEN( http_method_purge,        HTTP_PURGE,        PURGE )        \
  /* CalDAV */                      \
	RESTINIO_GEN( http_method_mkcalendar,   HTTP_MKCALENDAR,   MKCALENDAR )   \
  /* RFC-2068, section 19.6.1.2 */  \
	RESTINIO_GEN( http_method_link,         HTTP_LINK,         LINK )         \
	RESTINIO_GEN( http_method_unlink,       HTTP_UNLINK,       UNLINK ) 

//
// http_method_id_t
//
/*!
 * @brief A type for representation of HTTP method ID.
 *
 * RESTinio uses http_parser for working with HTTP-protocol.
 * HTTP-methods in http_parser are identified by `int`s like
 * HTTP_GET, HTTP_POST and so on.
 *
 * Usage of plain `int` is error prone. So since v.0.5.0 RESTinio contain
 * type http_method_id_t as type for ID of HTTP method.
 *
 * An instance of http_method_id_t contains two values:
 * * integer identifier from http_parser (like HTTP_GET, HTTP_POST and so on);
 * * a string representation of HTTP method ID (like "GET", "POST", "DELETE"
 * and so on).
 *
 * There is an important requirement for user-defined HTTP method IDs:
 * a pointer to string representation of HTTP method ID must outlive
 * the instance of http_method_id_t. It means that is safe to use string
 * literals or static strings, for example:
 * @code
 * constexpr const restinio::http_method_id_t my_http_method(255, "MY-METHOD");
 * @endcode
 *
 * @note 
 * Instances of http_method_id_t can't be used in switch() operator.
 * For example, you can't write that way:
 * @code
 * const int method_id = ...;
 * switch(method_id) {
 * 	case restinio::http_method_get(): ...; break;
 * 	case restinio::http_method_post(): ...; break;
 * 	case restinio::http_method_delete(): ...; break;
 * }
 * @endcode
 * In that case raw_id() method can be used:
 * @code
 * const int method_id = ...;
 * switch(method_id) {
 * 	case restinio::http_method_get().raw_id(): ...; break;
 * 	case restinio::http_method_post().raw_id(): ...; break;
 * 	case restinio::http_method_delete().raw_id(): ...; break;
 * }
 * @endcode
 *
 * @since v.0.5.0
 */
class http_method_id_t
{
	int m_value;
	const char * m_name;

public:
	static constexpr const int unknown_method = -1;

	constexpr http_method_id_t() noexcept
		:	m_value{ unknown_method }
		,	m_name{ "<undefined>" }
		{ }
	constexpr http_method_id_t(
		int value,
		const char * name ) noexcept
		:	m_value{ value }
		,	m_name{ name }
		{ }

	constexpr http_method_id_t( const http_method_id_t & ) noexcept = default;
	constexpr http_method_id_t &
	operator=( const http_method_id_t & ) noexcept = default;

	constexpr http_method_id_t( http_method_id_t && ) noexcept = default;
	constexpr http_method_id_t &
	operator=( http_method_id_t && ) noexcept = default;

	constexpr auto
	raw_id() const noexcept { return {}; }

	constexpr const char *
	c_str() const noexcept { return {}; }

	friend constexpr bool
	operator==( const http_method_id_t & a, const http_method_id_t & b ) noexcept { return {}; }

	friend constexpr bool
	operator!=( const http_method_id_t & a, const http_method_id_t & b ) noexcept { return {}; }

	friend constexpr bool
	operator<( const http_method_id_t & a, const http_method_id_t & b ) noexcept { return {}; }
};

inline std::ostream &
operator<<( std::ostream & to, const http_method_id_t & m )
{ __builtin_trap() /* STUB: not implemented */; }

// Generate helper funcs.
#define RESTINIO_HTTP_METHOD_FUNC_GEN( func_name, nodejs_code, method_name ) \
	inline constexpr http_method_id_t func_name() { \
		return { nodejs_code, #method_name }; \
	}

	RESTINIO_HTTP_METHOD_MAP( RESTINIO_HTTP_METHOD_FUNC_GEN )
#undef RESTINIO_HTTP_METHOD_FUNC_GEN

inline constexpr http_method_id_t
http_method_unknown()
{ return {}; }

//
// default_http_methods_t
//
/*!
 * @brief The default implementation for http_method_mapper.
 *
 * Since v.0.5.0 RESTinio allows to use modified versions of http_parser
 * libraries. Such modified versions can handle non-standard HTTP methods.
 * In that case a user should define its own http_method_mapper-type.
 * That http_method_mapper must contain static method from_nodejs for
 * mapping the http_parser's ID of HTTP method to an instance of
 * http_method_id_t.
 *
 * Class default_http_methods_t is the default implementation of
 * http_method_mapper-type for vanila version of http_parser.
 *
 * @since v.0.5.0
 */
class default_http_methods_t
{
public :
	inline static constexpr http_method_id_t
	from_nodejs( int value ) noexcept 
	{ return {}; }
};

//
// http_request_header
//

//! Req header.
struct http_request_header_t final
	:	public http_header_common_t
{
		static std::size_t
		memchr_helper( int chr , const char * from, std::size_t size )
		{ __builtin_trap() /* STUB: not implemented */; }

	public:
		http_request_header_t() = default;

		http_request_header_t(
			http_method_id_t method,
			std::string request_target_ )
			:	m_method{ method }
		{ __builtin_trap() /* STUB: not implemented */; }

		http_method_id_t
		method() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		method( http_method_id_t m ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		const std::string &
		request_target() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		request_target( std::string t )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Request URL-structure.
		//! \{

		//! Get the path part of the request URL.
		/*!
			If request target is `/weather/temperature?from=2012-01-01&to=2012-01-10`,
			then function returns string view on '/weather/temperature' part.
		*/
		string_view_t
		path() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get the query part of the request URL.
		/*!
			If request target is `/weather/temperature?from=2012-01-01&to=2012-01-10`,
			then function returns string view on 'from=2012-01-01&to=2012-01-10' part.
		*/
		string_view_t
		query() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }


		//! Get the fragment part of the request URL.
		/*!
			If request target is `/sobjectizerteam/json_dto-0.2#markdown-header-what-is-json_dto`,
			then function returns string view on 'markdown-header-what-is-json_dto' part.
		*/
		string_view_t
		fragment() const
		{ __builtin_trap() /* STUB: not implemented */; }
		//! \}

		//! Helpfull function for using in parser callback.
		void
		append_request_target( const char * at, size_t length )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		http_method_id_t m_method{ http_method_get() };
		std::string m_request_target;
		std::size_t m_query_separator_pos{ 0 };
		std::size_t m_fragment_separator_pos{ 0 };
};

//
// http_status_code_t
//

//! A handy wrapper for HTTP response status code.
class http_status_code_t
{
	public:
		constexpr http_status_code_t() noexcept
		{ }

		constexpr explicit http_status_code_t( std::uint16_t status_code ) noexcept
			:	m_status_code{ status_code }
		{ }

		constexpr auto
		raw_code() const noexcept
		{ return {}; }

		constexpr bool
		operator == ( const http_status_code_t & sc ) const noexcept
		{ return {}; }

		constexpr bool
		operator != ( const http_status_code_t & sc ) const noexcept
		{ return {}; }

		constexpr bool
		operator < ( const http_status_code_t & sc ) const noexcept
		{ return {}; }

	private:
		//! Status code value.
		std::uint16_t m_status_code{ 0 };
};

//! Helper for printing status_code to ostream.
/*!
 * @since v.0.7.1
 */
template< typename CharT, typename Traits >
inline std::basic_ostream<CharT, Traits> &
operator<<(
	std::basic_ostream<CharT, Traits> & to,
	const http_status_code_t & status_code )
{ __builtin_trap() /* STUB: not implemented */; }

namespace status_code
{

/** @name RFC 2616 status code list.
 * @brief Codes defined by RFC 2616: https://www.w3.org/Protocols/rfc2616/rfc2616-sec6.html#sec6.1.1.
*/
///@{

// Add '_', because 'continue is reserved word.'
constexpr http_status_code_t continue_{ 100 };

constexpr http_status_code_t switching_protocols{ 101 };
constexpr http_status_code_t ok{ 200 };
constexpr http_status_code_t created{ 201 };
constexpr http_status_code_t accepted{ 202 };
constexpr http_status_code_t non_authoritative_information{ 203 };
constexpr http_status_code_t no_content{ 204 };
constexpr http_status_code_t reset_content{ 205 };
constexpr http_status_code_t partial_content{ 206 };
constexpr http_status_code_t multiple_choices{ 300 };
constexpr http_status_code_t moved_permanently{ 301 };
constexpr http_status_code_t found{ 302 };
constexpr http_status_code_t see_other{ 303 };
constexpr http_status_code_t not_modified{ 304 };
constexpr http_status_code_t use_proxy{ 305 };
constexpr http_status_code_t temporary_redirect{ 307 };
constexpr http_status_code_t bad_request{ 400 };
constexpr http_status_code_t unauthorized{ 401 };
constexpr http_status_code_t payment_required{ 402 };
constexpr http_status_code_t forbidden{ 403 };
constexpr http_status_code_t not_found{ 404 };
constexpr http_status_code_t method_not_allowed{ 405 };
constexpr http_status_code_t not_acceptable{ 406 };
constexpr http_status_code_t proxy_authentication_required{ 407 };
constexpr http_status_code_t request_time_out{ 408 };
constexpr http_status_code_t conflict{ 409 };
constexpr http_status_code_t gone{ 410 };
constexpr http_status_code_t length_required{ 411 };
constexpr http_status_code_t precondition_failed{ 412 };

//413 Payload Too Large (RFC 7231)
// The request is larger than the server is willing or able to process.
// Previously called "Request Entity Too Large".[44]
constexpr http_status_code_t payload_too_large{ 413 };

// 414 URI Too Long (RFC 7231)
// The URI provided was too long for the server to process.
// Often the result of too much data being encoded as a query-string of a GET request,
// in which case it should be converted to a POST request.
// Called "Request-URI Too Long" previously.[46]
constexpr http_status_code_t uri_too_long{ 414 };

constexpr http_status_code_t unsupported_media_type{ 415 };
constexpr http_status_code_t requested_range_not_satisfiable{ 416 };
constexpr http_status_code_t expectation_failed{ 417 };
constexpr http_status_code_t internal_server_error{ 500 };
constexpr http_status_code_t not_implemented{ 501 };
constexpr http_status_code_t bad_gateway{ 502 };
constexpr http_status_code_t service_unavailable{ 503 };
constexpr http_status_code_t gateway_time_out{ 504 };
constexpr http_status_code_t http_version_not_supported{ 505 };
///@}

/** @name Additional status codes.
 * @brief Codes not covered with RFC 2616.
*/
///@{
	// RFC 7538
constexpr http_status_code_t permanent_redirect{ 308 };

	// RFC 2518
constexpr http_status_code_t processing{ 102 };
constexpr http_status_code_t multi_status{ 207 };
constexpr http_status_code_t unprocessable_entity{ 422 };
constexpr http_status_code_t locked{ 423 };
constexpr http_status_code_t failed_dependency{ 424 };
constexpr http_status_code_t insufficient_storage{ 507 };

	// RFC 6585
constexpr http_status_code_t precondition_required{ 428 };
constexpr http_status_code_t too_many_requests{ 429 };
constexpr http_status_code_t request_header_fields_too_large{ 431 };
constexpr http_status_code_t network_authentication_required{ 511 };
///@}

} /* namespace status_code */

//
// http_status_line_t
//

//! HTTP response header status line.
class http_status_line_t
{
	public:
		http_status_line_t()
		{ __builtin_trap() /* STUB: not implemented */; }

		http_status_line_t(
			http_status_code_t sc,
			std::string reason_phrase )
			:	m_status_code{ sc }
			,	m_reason_phrase{ std::move( reason_phrase ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		http_status_code_t
		status_code() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		status_code( http_status_code_t c ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		const std::string &
		reason_phrase() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		reason_phrase( std::string r )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		http_status_code_t m_status_code{ status_code::ok };
		std::string m_reason_phrase;
};

inline std::ostream &
operator << ( std::ostream & o, const http_status_line_t & status_line )
{ __builtin_trap() /* STUB: not implemented */; }

/** @name RFC 2616 statuses.
 * @brief Codes defined by RFC 2616: https://www.w3.org/Protocols/rfc2616/rfc2616-sec6.html#sec6.1.1.
*/
///@{

inline http_status_line_t status_continue()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_switching_protocols()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_ok()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_created()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_accepted()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_non_authoritative_information()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_no_content()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_reset_content()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_partial_content()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_multiple_choices()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_moved_permanently()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_found()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_see_other()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_not_modified()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_use_proxy()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_temporary_redirect()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_bad_request()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_unauthorized()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_payment_required()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_forbidden()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_not_found()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_method_not_allowed()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_not_acceptable()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_proxy_authentication_required()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_request_time_out()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_conflict()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_gone()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_length_required()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_precondition_failed()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_payload_too_large()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_uri_too_long()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_unsupported_media_type()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_requested_range_not_satisfiable()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_expectation_failed()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_internal_server_error()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_not_implemented()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_bad_gateway()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_service_unavailable()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_gateway_time_out()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_http_version_not_supported()
{ __builtin_trap() /* STUB: not implemented */; }
///@}

/** @name Additional statuses.
 * @brief Not covered with RFC 2616.
*/
///@{
	// RFC 7538
inline http_status_line_t status_permanent_redirect()
{ __builtin_trap() /* STUB: not implemented */; }

	// RFC 2518
inline http_status_line_t status_processing()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_multi_status()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_unprocessable_entity()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_locked()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_failed_dependency()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_insufficient_storage()
{ __builtin_trap() /* STUB: not implemented */; }

	// RFC 6585
inline http_status_line_t status_precondition_required()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_too_many_requests()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_request_header_fields_too_large()
{ __builtin_trap() /* STUB: not implemented */; }

inline http_status_line_t status_network_authentication_required()
{ __builtin_trap() /* STUB: not implemented */; }
///@}

//
// http_response_header_t
//

//! Resp header.
struct http_response_header_t final
	:	public http_header_common_t
{
	public:
		http_response_header_t()
		{ __builtin_trap() /* STUB: not implemented */; }

		http_response_header_t( http_status_line_t status_line )
			:	m_status_line{ std::move( status_line ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		http_status_code_t
		status_code() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		status_code( http_status_code_t c ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		const std::string &
		reason_phrase() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		reason_phrase( std::string r )
		{ __builtin_trap() /* STUB: not implemented */; }

		const http_status_line_t &
		status_line() const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		status_line( http_status_line_t sl )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		http_status_line_t m_status_line;
};

} /* namespace restinio */
