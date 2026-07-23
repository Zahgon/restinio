/*
	restinio
*/

/*!
	Regex engine for using std::regex.
*/

#pragma once

#include <pcre.h>

#include <restinio/impl/include_fmtlib.hpp>

#include <restinio/exception.hpp>

namespace restinio
{

namespace router
{

namespace pcre_details
{


//
// match_results_t
//

//! A wrapper class for working with pcre match results.
template < typename Traits >
struct match_results_t final
{
	struct matched_item_descriptor_t final
	{
		matched_item_descriptor_t(
			int begin,
			int end )
			:	m_begin{ begin }
			,	m_end{ end }
		{ __builtin_trap() /* STUB: not implemented */; }

		int m_begin;
		int m_end;
	};

	matched_item_descriptor_t
	operator [] ( std::size_t i ) const
	{ __builtin_trap() /* STUB: not implemented */; }

	std::size_t size() const { __builtin_trap() /* STUB: not implemented */; }

	std::size_t m_size{ 0 };
	std::array< int, 3 * Traits::max_capture_groups > m_submatches;
};

//
// regex_t
//

//! A wrapper for using pcre regexes in express_router.
class regex_t final
{
	public:
		regex_t() = default;
		regex_t( string_view_t r, int options )
		{ __builtin_trap() /* STUB: not implemented */; }

		regex_t( const regex_t & ) = delete;
		regex_t & operator = ( const regex_t & ) = delete;

		regex_t( regex_t && rw ) noexcept
			:	m_route_regex{ rw.m_route_regex }
		{ __builtin_trap() /* STUB: not implemented */; }

		regex_t & operator = ( regex_t && rw ) noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		~regex_t()
		{ __builtin_trap() /* STUB: not implemented */; }

		const pcre *
		pcre_regex() const
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		pcre * m_route_regex{ nullptr };

		void
		compile( string_view_t r, int options )
		{ __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace pcre_details */

//
// pcre_traits_t
//

//! PCRE traits.
template < std::size_t Max_Capture_Groups = 20, int Compile_Options = 0, int Match_Options = 0 >
struct pcre_traits_t
{
	static constexpr std::size_t max_capture_groups = Max_Capture_Groups;
	static constexpr int compile_options = Compile_Options;
	static constexpr int match_options = Match_Options;
};

//
// pcre_regex_engine_t
//

//! Regex engine implementation for PCRE.
template < typename Traits = pcre_traits_t<> >
struct pcre_regex_engine_t
{
	using compiled_regex_t = pcre_details::regex_t;
	using match_results_t = pcre_details::match_results_t< Traits >;
	using matched_item_descriptor_t = typename match_results_t::matched_item_descriptor_t;

	// Max itemes that can be captured be pcre engine.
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
