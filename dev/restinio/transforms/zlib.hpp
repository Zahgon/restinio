/*
	restinio
*/

/*!
	Transformator of data streams using zlib.

	@since v.0.4.4
*/

#pragma once

#include <restinio/impl/include_fmtlib.hpp>

#include <restinio/impl/string_caseless_compare.hpp>

#include <restinio/exception.hpp>
#include <restinio/string_view.hpp>
#include <restinio/message_builders.hpp>
#include <restinio/request_handler.hpp>

#include <zlib.h>

#include <string>
#include <cstring>

namespace restinio
{

namespace transforms
{

namespace zlib
{

//! Default reserve buffer size for zlib transformator.
//! @since v.0.4.4
constexpr std::size_t default_output_reserve_buffer_size = 256 * 1024;

/** @name Default values for zlib tuning parameters.
 * @brief Constants are defined with values provided by zlib.
 *
 * @since v.0.4.4
*/
///@{
constexpr int default_window_bits = MAX_WBITS;
constexpr int default_mem_level = MAX_MEM_LEVEL;
constexpr int default_strategy = Z_DEFAULT_STRATEGY;
///@}

//
// params_t
//

//! Parameters of performing data transformation with zlib.
/*
	@since v.0.4.4

	\note There is a special case for compression format: format_t::identity.
	If this format is set that zlib transformator is transparently copies
	input to output and so all other params are ignored.
*/
class params_t
{
	public:
		//! Types of transformation.
		enum class operation_t
		{
			//! Compress the input data.
			compress,
			//! Decompress input data.
			decompress
		};

		//! Formats of compressed data.
		enum class format_t
		{
			//! zlib format.
			deflate,
			//! gzip format
			gzip,
			//! Identity. With semantics descrobed here: https://developer.mozilla.org/en-US/docs/Web/HTTP/Headers/Accept-Encoding
			/*
				Means that no compression will be used and no header/trailer will be applied.
			*/
			identity
		};

		//! Init constructor.
		/*!
			It's better to use special functions to cunstruct
			initial params_t, see:
			deflate_compress(), deflate_decompress(),
			gzip_compress(), gzip_decompress(),
		*/
		params_t(
			//! Operation: compress or decompress.
			operation_t op,
			//! Foramt: deflate or gzip.
			format_t f,
			//! Compression level.
			int l = -1 )
			:	m_operation{ op }
			,	m_format{ f }
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Default constructor for identiry transformator
		params_t()
			:	m_operation{ operation_t::compress }
			,	m_format{ format_t::identity }
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get operation.
		operation_t operation() const { __builtin_trap() /* STUB: not implemented */; }

		//! Get format.
		format_t format() const { __builtin_trap() /* STUB: not implemented */; }

		//! Get compression level.
		/*!
			\note Makes sense only for compression operation.
		*/
		int level() const { __builtin_trap() /* STUB: not implemented */; }

		//! Set compression level.
		/*!
			Must be an integer value in the range of -1 to 9.

			\note Makes sense only for compression operation.
		*/
		params_t &
		level( int level_value ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set compression level.
		params_t &&
		level( int level_value ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get window_bits.
		int window_bits() const { __builtin_trap() /* STUB: not implemented */; }

		//! Set window_bits.
		/*!
			Must be an integer value in the range of 8 to MAX_WBITS.

			\note For descompress operation it is better to use default
			value of windows beats. See https://zlib.net/manual.html
			inflateInit2() description for details.
		*/
		params_t &
		window_bits( int window_bits_value ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set window_bits.
		params_t &&
		window_bits( int window_bits_value ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get compression mem_level.
		/*!
			\note Makes sense only for compression operation.
		*/
		int mem_level() const { __builtin_trap() /* STUB: not implemented */; }

		//! Set compression mem_level.
		/*!
			Must be an integer value in the range of 1 to 9.
			1 stands for minimum memory usage and
			9 stands for maximum memory usage.
			The amount of memory that can be used
			affects the quality of compression.

			\note Makes sense only for compression operation.
		*/
		params_t &
		mem_level( int mem_level_value ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set compression mem_level.
		params_t &&
		mem_level( int mem_level_value ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get compression strategy.
		/*!
			\note Makes sense only for compression operation.
		*/
		int strategy() const { __builtin_trap() /* STUB: not implemented */; }

		//! Set compression strategy.
		/*!
			Must be an integer value defined by one of
			zlib constants: Z_FILTERED, Z_HUFFMAN_ONLY,
			Z_RLE, Z_DEFAULT_STRATEGY.

			\note Makes sense only for compression operation.
		*/
		params_t &
		strategy( int strategy_value ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set compression strategy.
		params_t &&
		strategy( int strategy_value ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get the size initially reserved for buffer.
		/*!
			When using zlib transformator the outout buffer is used.
			The initial size of such buffer must be defined.
			zlib_t instance will use this parameter
			as the initial size of out buffer and as an increment size
			if out buffer must be enlarged.
		*/
		std::size_t reserve_buffer_size() const { __builtin_trap() /* STUB: not implemented */; }

		//! Set the size initially reserved for buffer.
		params_t &
		reserve_buffer_size( std::size_t size ) &
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Set the size initially reserved for buffer.
		params_t &&
		reserve_buffer_size( std::size_t size ) &&
		{ __builtin_trap() /* STUB: not implemented */; }

	private:
		//! Get the reference to self.
		params_t & reference_to_self() { __builtin_trap() /* STUB: not implemented */; }

		//! Transformation type.
		operation_t m_operation;

		//! Format to be used for compressed data.
		format_t m_format;

		//! Compression level.
		/*!
			An integer value in the range of -1 to 9.
		*/
		int m_level;

		int m_window_bits{ default_window_bits };
		int m_mem_level{ default_mem_level };
		int m_strategy{ default_strategy };

		//! Size initially reserved for buffer.
		std::size_t m_reserve_buffer_size{ default_output_reserve_buffer_size };
};

/** @name Create parameters for zlib transformators.
 * @brief A set of function helping to create params_t objects
 * ommiting some verbose deteils.
 *
 * Instead of writing something like this:
 * \code
 * params_t params{
 *     restinio::transforms::zlib::params_t::operation_t::compress,
 *     restinio::transforms::zlib::params_t::format_t::gzip,
 *     -1 };
 * \endcode
 * It is better to write the following:
 * \code
 * params_t params = restinio::transforms::zlib::make_gzip_compress_params();
 * \endcode
 *
 * @since v.0.4.4
*/
///@{
inline params_t
make_deflate_compress_params( int compression_level = -1 )
{ __builtin_trap() /* STUB: not implemented */; }

inline params_t
make_deflate_decompress_params()
{ __builtin_trap() /* STUB: not implemented */; }

inline params_t
make_gzip_compress_params( int compression_level = -1 )
{ __builtin_trap() /* STUB: not implemented */; }

inline params_t
make_gzip_decompress_params()
{ __builtin_trap() /* STUB: not implemented */; }

inline params_t
make_identity_params()
{ __builtin_trap() /* STUB: not implemented */; }
///@}

//
// zlib_t
//

//! Zlib transformator.
/*!
	Uses zlib (https://zlib.net) for gzip/deflate compresion/decompression.
	All higher level functionality that minimizes boilerplate code and makes
	compression and decompression logic less verbose is based on using zlib_t.

	Simple usage:
	\code
		namespace rtz = restinio::transforms::zlib;
		rtz::zlib_t z{ rtz::make_gzip_compress_params( compression_level ).level( 9 ) };
		z.write( input_data );
		z.complete();

		auto gziped_data = z.giveaway_output();
	\endcode

	Advanced usage:
	\code
	namespace rtz = restinio::transforms::zlib;
	rtz::zlib_t z{ rtz::make_gzip_compress_params( compression_level ).level( 9 ) };

	std::size_t processed_data = 0;
	for( const auto d : data_pieces )
	{
		z.write( d );

		// Track how much data is already processed:
		processed_data += d.size();

		if( processed_data > 1024 * 1024 )
		{
			// If more than 1Mb  is processed do flush.
			z.flush();
		}

		if( z.output_size() > 100 * 1024 )
		{
			// If more than 100Kb of data is ready, then append it to something.
			append_output( z.giveaway_output() );
		}
	}

	// Complete the stream and append remeining putput data.
	z.complete();
	append_output( z.giveaway_output() );
	\endcode


	@since v.0.4.4
*/
class zlib_t
{
	public:
		zlib_t( const params_t & transformation_params )
			:	m_params{ transformation_params }
		{ __builtin_trap() /* STUB: not implemented */; }

		zlib_t( const zlib_t & ) = delete;
		zlib_t( zlib_t && ) = delete;
		zlib_t & operator = ( const zlib_t & ) = delete;
		zlib_t & operator = ( zlib_t && ) = delete;

		~zlib_t()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get parameters of current transformation.
		const params_t & params() const { __builtin_trap() /* STUB: not implemented */; }

		//! Append input data.
		/*!
			Pushes a given data to zlib transform.
			\a input is the data to be compressed or decompressed.
		*/
		void
		write( string_view_t input )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Flush the zlib stream.
		/*!
			Flushes underlying zlib stream.
			All pending output is flushed to the output buffer.
		*/
		void
		flush()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Complete the stream.
		void
		complete()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get current accumulated output data
		/*!
			On this request a current accumulated output data is reterned.
			Move semantics is applied. Once current output is fetched
			zlib_t object resets its internal out buffer.

			In the following code:
			\code
			restinio::transformator::zlib_t z{ restinio::transformator::gzip_compress() };

			z.write( A );
			consume_out( z.giveaway_output() ); // (1)

			z.write( B );
			z.write( C );
			consume_out( z.giveaway_output() ); // (2)

			\endcode
			At the point (2) `consume_out()` function receives
			a string that is not an appended version of a string
			received in point (1).
		*/
		std::string
		giveaway_output()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get current output size.
		auto output_size() const { __builtin_trap() /* STUB: not implemented */; }

		//! Is operation complete?
		bool is_completed() const { __builtin_trap() /* STUB: not implemented */; }

	private:
		bool is_identity() const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Get zlib error message if it exists.
		const char *
		get_error_msg() const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Checks completion flag and throws if operation is is already completed.
		void
		ensure_operation_in_not_completed() const
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Increment internal buffer for receiving output.
		void
		inc_buffer()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Prepare out buffer for receiving data.
		auto
		prepare_out_buffer()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle incoming data for compression operation.
		/*
			Data and its size must be already in
			`m_zlib_stream.next_in`, `m_zlib_stream.avail_in`.
		*/
		void
		write_compress_impl( int flush )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Handle incoming data for decompression operation.
		/*
			Data and its size must be already in
			`m_zlib_stream.next_in`, `m_zlib_stream.avail_in`.
		*/
		void
		write_decompress_impl( int flush )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Parameters for zlib.
		const params_t m_params;

		//! Flag: was m_zlib_stream initialized properly.
		/*!
			If deflateInit2()/inflateInit2() was completed successfully
			it is needed to call deflateEnd()/inflateEnd().
		*/
		bool m_zlib_stream_initialized{ false };

		//! zlib stream.
		z_stream m_zlib_stream;

		//! Output buffer.
		std::string m_out_buffer;
		//! Next write pos in out buffer.
		std::size_t m_write_pos{ 0 };

		bool m_operation_is_complete{ false };
};

/** @name Helper functions for doing zlib transformation with less boilerplate.
 * @brief A set of handy functions helping to perform zlib transform in one line.
 *
 * Instead of writing something like this:
 * \code
 * restinio::transforms::zlib::zlib_t z{ restinio::transforms::zlib::gzip_compress() };
 * z.write( data );
 * z.complete();
 * body = z.giveaway_output();
 * \endcode
 * It is possible to write the following:
 * \code
 * body = restinio::transformators::zlib::gzip_compress( data );
 * \endcode
 *
 * @since v.0.4.4
*/
///@{

//! Do a specified zlib transformation.
inline std::string
transform( string_view_t input, const params_t & params )
{ __builtin_trap() /* STUB: not implemented */; }

inline std::string
deflate_compress( string_view_t input, int compression_level = -1 )
{ __builtin_trap() /* STUB: not implemented */; }

inline std::string
deflate_decompress( string_view_t input )
{ __builtin_trap() /* STUB: not implemented */; }

inline std::string
gzip_compress( string_view_t input, int compression_level = -1 )
{ __builtin_trap() /* STUB: not implemented */; }

inline std::string
gzip_decompress( string_view_t input )
{ __builtin_trap() /* STUB: not implemented */; }
///@}

//
// body_appender_t
//

template < typename Response_Output_Strategy >
class body_appender_t
{
	body_appender_t() = delete;
};

namespace impl
{

//! Check if operation is a copression, and throw if it is not.
inline void ensure_is_compression_operation( params_t::operation_t op )
{ __builtin_trap() /* STUB: not implemented */; }

//! Check if a pointer to zlib transformator is valid.
inline void ensure_valid_transforator( zlib_t * ztransformator )
{ __builtin_trap() /* STUB: not implemented */; }

//! Get token for copression format.
inline std::string content_encoding_token( params_t::format_t f )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace impl */

//
// body_appender_base_t
//

//! Base class for body appenders.
template < typename Response_Output_Strategy, typename Descendant >
class body_appender_base_t
{
	public:
		using resp_t = response_builder_t< Response_Output_Strategy >;

		body_appender_base_t( const params_t & params, resp_t & resp )
			:	m_ztransformator{ std::make_unique< zlib_t >( params ) }
			,	m_resp{ resp }
		{ __builtin_trap() /* STUB: not implemented */; }

		body_appender_base_t( const body_appender_base_t & ) = delete;
		body_appender_base_t & operator = ( const body_appender_base_t & ) = delete;
		body_appender_base_t & operator = ( body_appender_base_t && ) = delete;

		body_appender_base_t( body_appender_base_t && ba ) noexcept
			:	m_ztransformator{ std::move( ba.m_ztransformator ) }
			,	m_resp{ ba.m_resp }
		{ __builtin_trap() /* STUB: not implemented */; }

		virtual ~body_appender_base_t() { __builtin_trap() /* STUB: not implemented */; }

	protected:
		std::unique_ptr< zlib_t > m_ztransformator;
		resp_t & m_resp;
};

//! Base class for body appenders with restinio or user controlled output.
template < typename X_Controlled_Output, typename Descendant >
class x_controlled_output_body_appender_base_t
	:	public body_appender_base_t< X_Controlled_Output, Descendant >
{
	public:
		using base_type_t = body_appender_base_t< X_Controlled_Output, Descendant >;

		using base_type_t::base_type_t;

		//! Append a piece of data to response.
		Descendant &
		append( string_view_t input )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Complete zlib transformation operation.
		void
		complete()
		{ __builtin_trap() /* STUB: not implemented */; }
};

/** @name Body appender.
 * @brief Helper class for setting the body of response_builder_t<restinio_controlled_output_t>.
 *
 * Sample usage:
 * \code
 * namespace rtz = restinio::transforms::zlib;
 * auto resp = req->create_response();
 *
 * resp.append_header( restinio::http_field::server, "RESTinio" )
 *   .append_header_date_field()
 *   .append_header( restinio::http_field::content_type, "text/plain; charset=utf-8" );
 *
 * auto ba = rtz::gzip_body_appender( resp );
 * ba.append( some_data );
 * // ...
 * ba.append( some_more_data );
 * ba.complete();
 * resp.done();
 * \endcode
 *
 * @since v.0.4.4
*/
template <>
class body_appender_t< restinio_controlled_output_t >
	:	public x_controlled_output_body_appender_base_t<
					restinio_controlled_output_t,
					body_appender_t< restinio_controlled_output_t > >
{
	public:
		using base_type_t =
			x_controlled_output_body_appender_base_t<
				restinio_controlled_output_t,
				body_appender_t< restinio_controlled_output_t > >;

		//! Get the size of transformed body.
		auto
		size() const
		{ __builtin_trap() /* STUB: not implemented */; }

		using base_type_t::base_type_t;
};

/** @name Body appender.
 * @brief Helper class for setting the body of response_builder_t<user_controlled_output_t>.
 *
 * Sample usage:
 * \code
 * namespace rtz = restinio::transforms::zlib;
 * auto resp = req->create_response<user_controlled_output_t>();
 *
 * resp.append_header( restinio::http_field::server, "RESTinio" )
 *   .append_header_date_field()
 *   .append_header( restinio::http_field::content_type, "text/plain; charset=utf-8" );
 *
 * auto ba = rtz::gzip_body_appender( resp );
 * ba.append( some_data );
 * ba.flush();
 * // ...
 * ba.append( some_more_data );
 * ba.complete();
 * resp.done();
 * \endcode
 *
 * @since v.0.4.4
*/
template <>
class body_appender_t< user_controlled_output_t > final
	:	public x_controlled_output_body_appender_base_t<
					user_controlled_output_t,
					body_appender_t< user_controlled_output_t > >
{
	public:
		using base_type_t =
			x_controlled_output_body_appender_base_t<
				user_controlled_output_t,
				body_appender_t< user_controlled_output_t > >;

		using base_type_t::base_type_t;

		auto &
		flush()
		{ __builtin_trap() /* STUB: not implemented */; }
};


/** @name Body appender.
 * @brief Helper class for setting the body of response_builder_t<chunked_output_t>.
 *
 * Sample usage:
 * \code
 * namespace rtz = restinio::transforms::zlib;
 * auto resp = req->create_response<chunked_output_t>();
 *
 * resp.append_header( restinio::http_field::server, "RESTinio" )
 *   .append_header_date_field()
 *   .append_header( restinio::http_field::content_type, "text/plain; charset=utf-8" );
 *
 * auto ba = rtz::gzip_body_appender( resp );
 * ba.append( some_data );
 * ba.append( some_more_data );
 * ba.make_chunk(); // Flush copressed data and creates a chunk with it.
 * ba.flush(); // Send currently prepared chunks to client
 * // ...
 * // Copress the data and creates a chunk with it.
 * ba.make_chunk( even_more_data );
 * ba.flush(); // Send currently prepared chunks to client
 * // ...
 * ba.append( yet_even_more_data );
 * ba.append( last_data );
 * ba.complete(); // Creates last chunk, but doesn't send it to client.
 * ba.flush(); // Send chunk created by complete() call
 * // ...
 * resp.done();
 * \endcode
 *
 * @since v.0.4.4
*/
template <>
class body_appender_t< chunked_output_t > final
	:	public body_appender_base_t<
					chunked_output_t,
					body_appender_t< chunked_output_t > >
{
	public:
		using base_type_t =
			body_appender_base_t<
				chunked_output_t,
				body_appender_t< chunked_output_t > >;

		using base_type_t::base_type_t;

		//! Append data to be compressed.
		/*!
			Function only adds data to anderlying zlib stream
			and it doesn't affect target response right on here.
		*/
		auto &
		append( string_view_t input )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Append data to be compressed and adds current zlib transformator output
		//! as a new chunk.
		/*!
			Adds data and flushes zlib transformator.
			Then ready compressed data is taken and used as a new chunk
			of target response.
		*/
		auto &
		make_chunk( string_view_t input = string_view_t{} )
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Flushes currently available compressed data with possibly creating new chunk
		//! and then flushes target response.
		void
		flush()
		{ __builtin_trap() /* STUB: not implemented */; }

		//! Complete zlib transformation operation.
		void
		complete()
		{ __builtin_trap() /* STUB: not implemented */; }
};

//! Create body appender with given zlib transformation parameters.
//! @since v.0.4.4
template < typename Response_Output_Strategy >
body_appender_t< Response_Output_Strategy >
body_appender(
	response_builder_t< Response_Output_Strategy > & resp,
	const params_t & params )
{ __builtin_trap() /* STUB: not implemented */; }

//! Create body appender with deflate transformation and a given compression level.
//! @since v.0.4.4
template < typename Response_Output_Strategy >
body_appender_t< Response_Output_Strategy >
deflate_body_appender(
	response_builder_t< Response_Output_Strategy > & resp,
	int compression_level = -1 )
{ __builtin_trap() /* STUB: not implemented */; }

//! Create body appender with gzip transformation and a given compression level.
//! @since v.0.4.4
template < typename Response_Output_Strategy >
inline body_appender_t< Response_Output_Strategy >
gzip_body_appender(
	response_builder_t< Response_Output_Strategy > & resp,
	int compression_level = -1 )
{ __builtin_trap() /* STUB: not implemented */; }

//! Create body appender with gzip transformation and a given compression level.
//! @since v.0.4.4
template < typename Response_Output_Strategy >
inline body_appender_t< Response_Output_Strategy >
identity_body_appender(
	response_builder_t< Response_Output_Strategy > & resp,
	int = -1 )
{ __builtin_trap() /* STUB: not implemented */; }

//! Call a handler over a request body.
/*!
 * If body is encoded with either 'deflate' or 'gzip'
 * then it is decompressed and the handler is called.
 *
 * If body is encoded with 'identity' (or not specified)
 * the handler is called with original body.
 *
 * In other cases an exception is thrown.
 *
 * \tparam Handler a function object capable to handle std::string as an argument.
 *
 * Sample usage:
 * \code
 * namespace rtz = restinio::transforms::zlib;
 * auto decompressed_echo_handler( restinio::request_handle_t req )
 * {
 *   return
 *     rtz::handle_body(
 *       *req,
 *       [&]( auto body ){
 *         return
 *           req->create_response()
 *             .append_header( restinio::http_field::server, "RESTinio" )
 *             .append_header_date_field()
 *             .append_header(
 *               restinio::http_field::content_type,
 *               "text/plain; charset=utf-8" );
 *             .set_body( std::move( body ) )
 *             .done();
 *       } );
 * }
 * \endcode
 * @since v.0.4.4
*/
template < typename Extra_Data, typename Handler >
decltype(auto)
handle_body(
	const generic_request_t<Extra_Data> & req,
	Handler && handler )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace zlib */

} /* namespace transforms */

} /* namespace restinio */
