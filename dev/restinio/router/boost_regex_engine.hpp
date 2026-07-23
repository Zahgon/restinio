/*
	restinio
*/

/*!
	Regex engine for using std::regex.
*/

#pragma once

#include <boost/regex.hpp>

namespace restinio
{

namespace router
{

//
// boost_regex_engine_t
//

//! Regex engine implementation for using with standard regex implementation.
struct boost_regex_engine_t
{
	using compiled_regex_t = boost::regex;
	using match_results_t = std::vector< std::pair< std::size_t, size_t > >;
	using matched_item_descriptor_t = match_results_t::value_type;

	static constexpr std::size_t
	max_capture_groups()
	{ return {}; }

	//! Create compiled regex object for a given route.
	static auto
	compile_regex(
		//! Regular expression (the pattern).
		string_view_t r,
		//! Option for case sensativity.
		bool is_case_sensative )
	{ __builtin_trap() /* STUB: not implemented */; }

	//! Wrapper function for matching logic invokation.
	static auto
	try_match(
		string_view_t target_path,
		const compiled_regex_t & r,
		match_results_t & match_results )
	{ __builtin_trap() /* STUB: not implemented */; }

	//! Get the beginning of a submatch.
	static auto
	submatch_begin_pos( const matched_item_descriptor_t & m )
	{ __builtin_trap() /* STUB: not implemented */; }

	//! Get the end of a submatch.
	static auto
	submatch_end_pos( const matched_item_descriptor_t & m )
	{ __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace router */

} /* namespace restinio */
