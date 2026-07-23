/*
	restinio
*/

/*!
	Utility for converting express.js style routes to regexp.

	Code adopted from https://github.com/pillarjs/path-to-regexp.
*/
#pragma once

#include <cassert>
#include <regex>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <iterator>

#include <restinio/impl/include_fmtlib.hpp>

#include <restinio/exception.hpp>
#include <restinio/string_view.hpp>

namespace restinio
{

namespace path2regex
{

namespace impl
{

//
// escape_group()
//

//! Escapes not allowed symbols in a sub-match group assigned to a parameter.
inline auto
escape_group( const std::string & group )
{ __builtin_trap() /* STUB: not implemented */; }

//
// escape_string()
//

//! Excape regex control chars.
inline auto
escape_string( const std::string & group )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace impl */

//
// options_t
//

//! Options for matching routes.
class options_t
{
	public:
		options_t &
		sensitive( bool s ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		options_t &&
		sensitive( bool s ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		bool
		sensitive() const
		{ __builtin_trap() /* STUB: not implemented */; }

		options_t &
		strict( bool p ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		options_t &&
		strict( bool p ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		bool
		strict() const
		{ __builtin_trap() /* STUB: not implemented */; }

		options_t &
		ending( bool p ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		options_t &&
		ending( bool p ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		bool
		ending() const
		{ __builtin_trap() /* STUB: not implemented */; }

		options_t &
		delimiter( std::string p ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		options_t &&
		delimiter( std::string p ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		const std::string &
		delimiter() const
		{ __builtin_trap() /* STUB: not implemented */; }

		std::string
		make_delimiter( std::string d ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		options_t &
		delimiters( std::string p ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		options_t &&
		delimiters( std::string p ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		const std::string &
		delimiters() const
		{ __builtin_trap() /* STUB: not implemented */; }

		options_t &
		ends_with( std::vector< std::string > p ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		options_t &&
		ends_with( std::vector< std::string > p ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		const std::vector< std::string > &
		ends_with() const
		{ __builtin_trap() /* STUB: not implemented */; }

		std::string
		make_ends_with() const
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		//! When true the route will be case sensitive.
		bool m_sensitive{ false };

		//! When false the trailing slash is optional.
		bool m_strict{ false };

		//! When false the path will match at the beginning.
		bool m_ending{ true };

		//! Path delimiter.
		std::string m_delimiter{ "/" };

		//! Path delimiters.
		std::string m_delimiters{ "./" };

		//! Path delimiter.
		std::vector< std::string > m_ends_with;
};

//
// param_appender_t
//

//! Appends sub-match as a request parameter to specified container.
template < typename Route_Param_Appender >
using param_appender_t =
	std::function< void ( Route_Param_Appender &, string_view_t ) >;

//
// param_appender_sequence_t
//

//! A sequence of appenders for submatches.
template < typename Route_Param_Appender >
using param_appender_sequence_t = std::vector< param_appender_t< Route_Param_Appender > >;

//
// make_param_setter
//

//! Create default appender for named parameter.
template < typename Route_Param_Appender >
inline param_appender_t< Route_Param_Appender >
make_param_setter( string_view_t key )
{ __builtin_trap() /* STUB: not implemented */; }

//! Create default appender indexed parameter.
template < typename Route_Param_Appender >
inline param_appender_t< Route_Param_Appender >
make_param_setter( std::size_t )
{ __builtin_trap() /* STUB: not implemented */; }

namespace impl
{

//
// string_view_buffer_storage_appender_t
//

//! Appender for names to a given buffered string.
template < typename Container >
class string_view_buffer_storage_appender_t final
{
	public:
		string_view_buffer_storage_appender_t( std::size_t reserve_size, Container & buffer )
			:	m_buffer{ buffer }
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Appends a given name to buffer,
		//! and returns a string view object within the context of a buffer.
		string_view_t
		append_name( const std::string & name )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! A stub for indexed paramaters.
		std::size_t
		append_name( std::size_t i ) const
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		Container & m_buffer;
};

using names_buffer_appender_t = string_view_buffer_storage_appender_t< std::string >;

//! The main path matching expression.
constexpr auto path_regex_str =
	R"((\\.)|(?:\:(\w+)(?:\(((?:\\.|[^\\()])+)\))?|\(((?:\\.|[^\\()])+)\))([+*?])?)";

enum class token_type_t : std::uint8_t
{
	plain_string,
	capturing_token
};

//
// token_t
//

//! Base class for token variants.
template < typename Route_Param_Appender >
class token_t
{
	public:
		token_t() = default;
		token_t( const token_t & ) = delete;
		token_t( token_t && ) = delete;
		virtual ~token_t() = default;

		virtual token_type_t
		append_self_to(
			std::string & route,
			param_appender_sequence_t< Route_Param_Appender > & param_appender_sequence,
			names_buffer_appender_t & names_buffer_appender ) const = 0;

		virtual bool
		is_end_delimited( const std::string & ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }
};

template < typename Route_Param_Appender >
using token_unique_ptr_t = std::unique_ptr< token_t< Route_Param_Appender > >;

template < typename Route_Param_Appender >
using token_list_t = std::vector< token_unique_ptr_t< Route_Param_Appender > >;

//
// plain_string_token_t
//

//! Plain str token.
template < typename Route_Param_Appender >
class plain_string_token_t final : public token_t< Route_Param_Appender >
{
	public:
		plain_string_token_t( const std::string & path )
			:	m_escaped_path{ escape_string( path ) }
			,	m_last_char{ path.back() }
		{ __builtin_trap() /* STUB: not implemented */; }

		virtual token_type_t
		append_self_to(
			std::string & route,
			param_appender_sequence_t< Route_Param_Appender > &,
			names_buffer_appender_t & ) const override
		{ __builtin_trap() /* STUB: not implemented */; }

		virtual bool
		is_end_delimited( const std::string & delimiters ) const noexcept override
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		//! Already escaped piece of the route.
		const std::string m_escaped_path;
		const char m_last_char;
};

template < typename Route_Param_Appender >
token_unique_ptr_t< Route_Param_Appender >
create_token( std::string path )
{ __builtin_trap() /* STUB: not implemented */; }

//
// parameter_token_t
//

//! Token for paramater (named/indexed).
template < typename Route_Param_Appender, typename Name >
class parameter_token_t final : public token_t< Route_Param_Appender >
{
	public:
		parameter_token_t( const parameter_token_t & ) = delete;
		parameter_token_t( parameter_token_t && ) = delete;

		parameter_token_t(
			Name name,
			const std::string & prefix,
			std::string delimiter,
			bool optional,
			bool repeat,
			bool partial,
			std::string pattern )
			:	m_name{ std::move( name ) }
			,	m_escaped_prefix{ escape_string( prefix ) }
			,	m_delimiter{ std::move( delimiter ) }
			,	m_optional{ optional }
			,	m_repeat{ repeat }
			,	m_partial{ partial }
			,	m_pattern{ std::move( pattern ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		virtual token_type_t
		append_self_to(
			std::string & route,
			param_appender_sequence_t< Route_Param_Appender > & param_appender_sequence,
			names_buffer_appender_t & names_buffer_appender ) const override
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		const Name m_name;
		const std::string m_escaped_prefix;
		const std::string m_delimiter;
		const bool m_optional;
		const bool m_repeat;
		const bool m_partial;
		const std::string m_pattern;
};

//
// create_token()
//

//! Creates tokent for specific parameter.
template < typename Route_Param_Appender, typename Name >
inline token_unique_ptr_t< Route_Param_Appender >
create_token(
	Name name,
	std::string prefix,
	std::string delimiter,
	bool optional,
	bool repeat,
	bool partial,
	std::string pattern )
{ __builtin_trap() /* STUB: not implemented */; }

//! Indexes for different groups in matched result
//! (used when extracting tokens from initial route).
//! \{
constexpr std::size_t group_escaped_idx = 1;
constexpr std::size_t group_name_idx = 2;
constexpr std::size_t group_capture_idx = 3;
constexpr std::size_t group_group_idx = 4;
constexpr std::size_t group_modifier_idx = 5;
//! \}

//! Checks that string doesn't contain non-excaped brackets
inline std::string
check_no_unescaped_brackets( string_view_t strv, std::size_t base_pos )
{ __builtin_trap() /* STUB: not implemented */; }

//
// handle_param_token()
//

//! Handling of a parameterized token.
template < typename Route_Param_Appender, typename MATCH >
inline void
handle_param_token(
	const options_t & options,
	const MATCH & match,
	std::string & path,
	bool & path_escaped,
	token_list_t< Route_Param_Appender > & result )
{ __builtin_trap() /* STUB: not implemented */; }

//
// parse()
//

//! Parse a string for the raw tokens.
template < typename Route_Param_Appender >
token_list_t< Route_Param_Appender >
parse( string_view_t route_sv, const options_t & options )
{ __builtin_trap() /* STUB: not implemented */; }

//
// route_regex_matcher_data_t
//

//! Resulting regex and param extraction for a specific route.
template < typename Route_Param_Appender, typename Regex_Engine >
struct route_regex_matcher_data_t
{
	route_regex_matcher_data_t() = default;
	route_regex_matcher_data_t( const route_regex_matcher_data_t & ) = delete;
	route_regex_matcher_data_t & operator = ( const route_regex_matcher_data_t & ) = delete;

	route_regex_matcher_data_t( route_regex_matcher_data_t && ) = default;
	route_regex_matcher_data_t & operator = ( route_regex_matcher_data_t && ) = delete;

	using regex_t = typename Regex_Engine::compiled_regex_t;

	regex_t m_regex;

	//! Char buffer for holding named paramaters.
	/*!
		In order to store named parameters 'names' in a continous block of memory
		and use them in param_appender_sequence items as string_view.
	*/
	std::shared_ptr< std::string > m_named_params_buffer;

	//! Appenders for captured values (names/indexed groups).
	param_appender_sequence_t< Route_Param_Appender > m_param_appender_sequence;
};

//
// tokens2regexp()
//

//! Makes route regex matcher out of path tokens.
template < typename Route_Param_Appender, typename Regex_Engine >
auto
tokens2regexp(
	string_view_t path,
	const token_list_t< Route_Param_Appender > & tokens,
	const options_t & options )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace impl */

//
// path2regex()
//

//! The main path matching regexp.
template < typename Route_Param_Appender, typename Regex_Engine >
inline auto
path2regex(
	string_view_t path,
	const options_t & options )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace path2regex */

} /* namespace restinio */
