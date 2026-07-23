/*
	restinio
*/

/*!
	Sendfile routine definitions (posix implementation).

	@since v.0.4.3
*/

#pragma once

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <iostream>

namespace restinio
{

#if defined( __FreeBSD__ )
	#define RESTINIO_FREEBSD_TARGET
#elif defined(__APPLE__) && defined( __MACH__ )
	#define RESTINIO_MACOS_TARGET
#endif

/** @name Aliases for sendfile operation.
 */
///@{
using file_descriptor_t = int;
using file_offset_t = std::int64_t;
using file_size_t = std::uint64_t;
///@}

/** @name File operations.
 * @brief A minimal set of file operations.
 *
 * Incapsulates details of native API for a set of file operations neccessary
 * for sendfile_t class implementation.
 */
///@{

//! Get file descriptor which stands for null.
[[nodiscard]]
constexpr file_descriptor_t null_file_descriptor(){ return {}; }

//! Open file.
[[nodiscard]]
inline file_descriptor_t
open_file( const char * file_path)
{ __builtin_trap() /* STUB: not implemented */; }

/*!
 * @brief Helper function that accepts std::filesystem::path.
 *
 * Just delegates all real work to open_file(const char *).
 *
 * @attention
 * Uses std::filesystem::path::c_str() to get file name and pass it
 * to the actual open_file implementation. It means that we assume
 * that file systems on POSIX uses UTF-8 natively and that
 * @a file_path is specified in UTF-8.
 *
 * @since v.0.7.1
 */
[[nodiscard]]
inline file_descriptor_t
open_file( const std::filesystem::path & file_path )
{ __builtin_trap() /* STUB: not implemented */; }

//! Get file meta.
template < typename META >
[[nodiscard]]
META
get_file_meta( file_descriptor_t fd )
{ __builtin_trap() /* STUB: not implemented */; }

//! Close file by its descriptor.
inline void
close_file( file_descriptor_t fd )
{ __builtin_trap() /* STUB: not implemented */; }
///@}

} /* namespace restinio */
