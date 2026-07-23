/*
	restinio
*/

/*!
	Express.js style router.
*/

#pragma once

#include <restinio/router/impl/target_path_holder.hpp>
#include <restinio/router/non_matched_request_handler.hpp>

#include <restinio/path2regex/path2regex.hpp>

#include <restinio/router/std_regex_engine.hpp>
#include <restinio/router/method_matcher.hpp>

#include <restinio/utils/from_string.hpp>
#include <restinio/utils/percent_encoding.hpp>

#include <map>
#include <optional>
#include <vector>

namespace restinio
{

namespace router
{

namespace impl
{

struct route_params_accessor_t;

} /* namespace impl */

//
// route_params_t
//

//! Parameters extracted from route.
/*!
	Holds values of parameters extracted from route.

	All values are stored as string views,
	route_params_t instance owns bufers used by these views.
	And that leads to following limittions:
	once a copy of a string view is created it is
	important to use it with respect to life time of route_params_t
	instance to which this parameter bind belongs.
	String view is valid during route_params_t
	instance life time.
*/
class route_params_t final
{
	public:
		using named_parameters_container_t =
			std::vector< std::pair< string_view_t, string_view_t > >;
		using indexed_parameters_container_t =
			std::vector< string_view_t >;

	private:
		friend struct impl::route_params_accessor_t;

		void
		match(
			std::unique_ptr< char[] > request_target,
			std::shared_ptr< std::string > key_names_buffer,
			string_view_t match,
			named_parameters_container_t named_parameters,
			indexed_parameters_container_t indexed_parameters )
		{ __builtin_trap() /* STUB: not implemented */; }

	public:
		route_params_t() = default;

		route_params_t( route_params_t && ) = default;
		route_params_t & operator = ( route_params_t && ) = default;

		route_params_t( const route_params_t & ) = delete;
		route_params_t & operator = ( const route_params_t & ) = delete;

		//! Matched route.
		string_view_t match() const noexcept { __builtin_trap() /* STUB: not implemented */; }

		//! Get named parameter.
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

		//! Get indexed parameter.
		string_view_t
		operator [] ( std::size_t i ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get number of parameters.
		//! \{
		auto named_parameters_size() const noexcept { __builtin_trap() /* STUB: not implemented */; }
		auto indexed_parameters_size() const noexcept { __builtin_trap() /* STUB: not implemented */; }
		//! \}

	private:
		named_parameters_container_t::const_iterator
		find_named_parameter( string_view_t key ) const noexcept
		{ __builtin_trap() /* STUB: not implemented */; }

		named_parameters_container_t::const_reference
		find_named_parameter_with_check( string_view_t key ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! A raw request target.
		/*!
			All parameters values are defined as string views
			refering parts of this beffer.

			\note `std::unique_ptr< char[] >` is used here on purpose,
			because if we consider std::string, then it has an issue
			when SSO is applied. It is important that
			parameters that refering buffer are valid after move operations with
			the buffer. And std::strings with SSO applied cannot guarantee this.
			Vector on the other hand gives this guarantee.
		*/
		std::unique_ptr< char[] > m_request_target;

		//! Shared buffer for string_view of named parameterts names.
		std::shared_ptr< std::string > m_key_names_buffer;

		//! Matched pattern.
		string_view_t m_match;

		//! Named params.
		named_parameters_container_t m_named_parameters;

		//! Indexed params.
		indexed_parameters_container_t m_indexed_parameters;
};

namespace impl
{

//
// route_params_accessor_t
//

//! Route params private internals accessor.
struct route_params_accessor_t
{
	//! Init parameters with a matched route params.
	static void
	match(
		route_params_t & rp,
		std::unique_ptr< char[] > request_target,
		std::shared_ptr< std::string > key_names_buffer,
		string_view_t match_,
		route_params_t::named_parameters_container_t named_parameters,
		route_params_t::indexed_parameters_container_t indexed_parameters )
	{ __builtin_trap() /* STUB: not implemented */; }

	//! Get values containers for all parameters (used in unit tests).
	//! \{
	static const auto &
	named_parameters( const route_params_t & rp ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

	static const auto &
	indexed_parameters( const route_params_t & rp ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }
	//! \}
};

//
// route_params_appender_t
//

//! Helper class for gthering parameters from route.
class route_params_appender_t
{
	public:
		route_params_appender_t(
			route_params_t::named_parameters_container_t & named_parameters,
			route_params_t::indexed_parameters_container_t & indexed_parameters )
			:	m_named_parameters{ named_parameters }
			,	m_indexed_parameters{ indexed_parameters }
		{ __builtin_trap() /* STUB: not implemented */; }

		route_params_appender_t( const route_params_appender_t & ) = delete;
		route_params_appender_t( route_params_appender_t && ) = delete;
		route_params_appender_t & operator = ( const route_params_appender_t & ) = delete;
		route_params_appender_t & operator = ( route_params_appender_t && ) = delete;

		void
		add_named_param( string_view_t key, string_view_t value )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		add_indexed_param( string_view_t value )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		route_params_t::named_parameters_container_t & m_named_parameters;
		route_params_t::indexed_parameters_container_t & m_indexed_parameters;
};

using param_appender_sequence_t =
	path2regex::param_appender_sequence_t< route_params_appender_t >;

//
// route_matcher_t
//

//! A matcher for a given path.
template < typename Regex_Engine = std_regex_engine_t >
class route_matcher_t
{
	public:
		using regex_t = typename Regex_Engine::compiled_regex_t;
		using match_results_t = typename Regex_Engine::match_results_t;

		//! Creates matcher with a given parameters.
		route_matcher_t(
			http_method_id_t method,
			regex_t route_regex,
			std::shared_ptr< std::string > named_params_buffer,
			param_appender_sequence_t param_appender_sequence )
			:	m_route_regex{ std::move( route_regex ) }
			,	m_named_params_buffer{ std::move( named_params_buffer ) }
			,	m_param_appender_sequence{ std::move( param_appender_sequence ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		/*!
		 * Creates matcher with a given parameters.
		 *
		 * This constructor is intended for cases where method_matcher is
		 * specified as object of class derived from method_matcher_t.
		 *
		 * @since v.0.6.6
		 */
		template< typename Method_Matcher >
		route_matcher_t(
			Method_Matcher && method_matcher,
			regex_t route_regex,
			std::shared_ptr< std::string > named_params_buffer,
			param_appender_sequence_t param_appender_sequence )
			:	m_route_regex{ std::move( route_regex ) }
			,	m_named_params_buffer{ std::move( named_params_buffer ) }
			,	m_param_appender_sequence{ std::move( param_appender_sequence ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		route_matcher_t() = default;
		route_matcher_t( route_matcher_t && ) = default;

		//! Try to match a given request target with this route.
		bool
		match_route(
			target_path_holder_t & target_path,
			route_params_t & parameters ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		inline bool
		operator () (
			const http_request_header_t & h,
			target_path_holder_t & target_path,
			route_params_t & parameters ) const
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		//! HTTP method to match.
		buffered_matcher_holder_t m_method_matcher;

		//! Regex of a given route.
		regex_t m_route_regex;

		//! Buffer for named parameters names string views.
		std::shared_ptr< std::string > m_named_params_buffer;

		//! Parameters values.
		param_appender_sequence_t m_param_appender_sequence;
};

} /* namespace impl */

//
// generic_express_request_handler_t
//
/*!
 * @brief Type of generic handler for one route.
 *
 * Since v.0.6.13 some extra-data can be incorporated into request-object.
 * In that case request-handler will have a different format in
 * comparison with previous versions. The type generic_express_request_handler_t
 * describes a request-handler when extra-data of type @a Extra_Data is
 * bound to request object.
 *
 * @note
 * If the default extra-data-factory in specified in server's traits
 * then the old type express_request_handler_t can be used for
 * the simplicity.
 *
 * @since v.0.6.13
 */
template< typename Extra_Data >
using generic_express_request_handler_t = std::function<
		request_handling_status_t(
				generic_request_handle_t<Extra_Data>,
				route_params_t )
	>;

//
// express_request_handler_t
//
/*!
 * @brief Type of a handler for one route in the case when there is
 * no extra-data in request object.
 *
 * Since v.0.6.13 it's just an alias for generic_express_request_handler_t
 * for the case when the default extra-data-factory is used in
 * server's traits.
 */
using express_request_handler_t =
		generic_express_request_handler_t< no_extra_data_factory_t::data_t >;

//
// generic_express_route_entry_t
//

//! A single generic express route entry.
/*!
	Might be helpful for use without express_router_t,
	if only a single route is needed.
	It gives the same help with route parameters.
*/
template<
	typename Regex_Engine,
	typename Extra_Data_Factory >
class generic_express_route_entry_t
{
	public:
		using actual_request_handler_t = generic_express_request_handler_t<
				typename Extra_Data_Factory::data_t
			>;
		using actual_request_handle_t = generic_request_handle_t<
				typename Extra_Data_Factory::data_t
			>;

	private:
		using matcher_init_data_t =
			path2regex::impl::route_regex_matcher_data_t<
					impl::route_params_appender_t,
					Regex_Engine >;

		template< typename Method_Matcher >
		generic_express_route_entry_t(
			Method_Matcher && method_matcher,
			matcher_init_data_t matcher_data,
			actual_request_handler_t handler )
			:	m_matcher{
					std::forward<Method_Matcher>( method_matcher ),
					std::move( matcher_data.m_regex ),
					std::move( matcher_data.m_named_params_buffer ),
					std::move( matcher_data.m_param_appender_sequence ) }
			,	m_handler{ std::move( handler ) }
		{ __builtin_trap() /* STUB: not implemented */; }

	public:
		generic_express_route_entry_t(
				const generic_express_route_entry_t & ) = delete;
		generic_express_route_entry_t & operator=(
				const generic_express_route_entry_t & ) = delete;

		generic_express_route_entry_t() = default;
		generic_express_route_entry_t(
				generic_express_route_entry_t && ) = default;

		generic_express_route_entry_t &
		operator=( generic_express_route_entry_t && ) = default;

		template< typename Method_Matcher >
		generic_express_route_entry_t(
			Method_Matcher && method_matcher,
			string_view_t route_path,
			const path2regex::options_t & options,
			actual_request_handler_t handler )
			:	generic_express_route_entry_t{
					std::forward<Method_Matcher>( method_matcher ),
					path2regex::path2regex< impl::route_params_appender_t, Regex_Engine >(
						route_path,
						options ),
					std::move( handler ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		template< typename Method_Matcher >
		generic_express_route_entry_t(
			Method_Matcher && method_matcher,
			string_view_t route_path,
			actual_request_handler_t handler )
			:	generic_express_route_entry_t{
					std::forward<Method_Matcher>( method_matcher ),
					route_path,
					path2regex::options_t{},
					std::move( handler ) }
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Checks if request header matches entry,
		//! and if so, set route params.
		[[nodiscard]]
		bool
		match(
			const http_request_header_t & h,
			impl::target_path_holder_t & target_path,
			route_params_t & params ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Calls a handler of given request with given params.
		[[nodiscard]]
		request_handling_status_t
		handle( actual_request_handle_t rh, route_params_t rp ) const
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		impl::route_matcher_t< Regex_Engine > m_matcher;
		actual_request_handler_t m_handler;
};

//
// express_route_entry_t
//
/*!
 * @brief An alias for a single route entry in the case when the default
 * extra-data-factory is used in server's traits.
 *
 * Since v.0.6.13 this name is just an alias for generic_express_route_entry_t.
 */
template<
	typename Regex_Engine = std_regex_engine_t >
using express_route_entry_t = generic_express_route_entry_t<
		Regex_Engine,
		no_extra_data_factory_t >;

//
// generic_express_router_t
//

//! Generic Express.js style router.
/*!
	Express routers acts as a request handler (it means it is a function-object
	that can be called as a restinio request handler).  It aggregates several
	endpoint-handlers and picks one or none of them to handle the request.  The
	choice of the handler to execute depends on request target and HTTP method.

	If router finds no handler matching the request then request is considered
	unmatched.

	It is possible to set a handler for unmatched requests, otherwise router
	rejects the request and RESTinio takes care of it.

	There is a difference between ordinary restinio request handler and the one
	that is used with experss router: generic_express_request_handler_t.  The
	signature of a handlers that can be put in router has an additional
	parameter -- a container with parameters extracted from URI (request
	target).

	@tparam Regex_Engine Type of regex-engine to be used.

	@tparam Extra_Data_Factory Type of extra-data-factory specified in
	server's traits.
*/
template<
	typename Regex_Engine,
	typename Extra_Data_Factory >
class generic_express_router_t
{
	public:
		using actual_request_handle_t =
				generic_request_handle_t< typename Extra_Data_Factory::data_t >;
		using actual_request_handler_t =
				typename generic_express_route_entry_t<
						Regex_Engine,
						Extra_Data_Factory
					>::actual_request_handler_t;
		using non_matched_handler_t =
				generic_non_matched_request_handler_t<
						typename Extra_Data_Factory::data_t
				>;

		generic_express_router_t() = default;
		generic_express_router_t( generic_express_router_t && ) = default;

		[[nodiscard]]
		request_handling_status_t
		operator()( actual_request_handle_t req ) const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Add handlers.
		//! \{
		template< typename Method_Matcher >
		void
		add_handler(
			Method_Matcher && method_matcher,
			string_view_t route_path,
			actual_request_handler_t handler )
		{ __builtin_trap() /* STUB: not implemented */; }

		template< typename Method_Matcher >
		void
		add_handler(
			Method_Matcher && method_matcher,
			string_view_t route_path,
			const path2regex::options_t & options,
			actual_request_handler_t handler )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		http_delete(
			string_view_t route_path,
			actual_request_handler_t handler )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		http_delete(
			string_view_t route_path,
			const path2regex::options_t & options,
			actual_request_handler_t handler )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		http_get(
			string_view_t route_path,
			actual_request_handler_t handler )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		http_get(
			string_view_t route_path,
			const path2regex::options_t & options,
			actual_request_handler_t handler )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		http_head(
			string_view_t route_path,
			actual_request_handler_t handler )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		http_head(
			string_view_t route_path,
			const path2regex::options_t & options,
			actual_request_handler_t handler )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		http_post(
			string_view_t route_path,
			actual_request_handler_t handler )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		http_post(
			string_view_t route_path,
			const path2regex::options_t & options,
			actual_request_handler_t handler )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		http_put(
			string_view_t route_path,
			actual_request_handler_t handler )
		{ __builtin_trap() /* STUB: not implemented */; }

		void
		http_put(
			string_view_t route_path,
			const path2regex::options_t & options,
			actual_request_handler_t handler )
		{ __builtin_trap() /* STUB: not implemented */; }
		//! \}

		//! Set handler for requests that don't match any route.
		void
		non_matched_request_handler( non_matched_handler_t nmrh )
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		using route_entry_t = generic_express_route_entry_t<
				Regex_Engine,
				Extra_Data_Factory
		>;

		//! A list of existing routes.
		std::vector< route_entry_t > m_handlers;

		//! Handler that is called for requests that don't match any route.
		non_matched_handler_t m_non_matched_request_handler;
};

//
// express_router_t
//
/*!
 * @brief A type of express-like router for the case when the default
 * extra-data-factory is specified in the server's traits.
 *
 * Since v.0.6.13 this type is just an alias for generic_express_router_t
 * with the default extra-data-factory type.
 *
 * @tparam Regex_Engine Type of regex-engine to be used.
 */
template<
	typename Regex_Engine = std_regex_engine_t >
using express_router_t = generic_express_router_t<
		Regex_Engine,
		no_extra_data_factory_t >;

} /* namespace router */

//! Cast named parameter value to a given type.
template < typename Value_Type >
Value_Type
get( const router::route_params_t & params, string_view_t key )
{ __builtin_trap() /* STUB: not implemented */; }

//! Cast indexed parameter value to a given type.
template < typename Value_Type >
Value_Type
get( const router::route_params_t & params, std::size_t index )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace restinio */
