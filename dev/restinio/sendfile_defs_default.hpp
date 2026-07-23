/*
	restinio
*/

/*!
	Sendfile routine definitions (default implementation via <cstdio>).

	@since v.0.4.3
*/

#pragma once

#include <cstdio>
#include <cerrno>

// for fixing #199 (https://github.com/Stiffstream/restinio/issues/199)
// fopen_s seems to be defined in the global namespace.
#include <stdio.h>

namespace restinio
{

/** @name Aliases for sendfile operation.
 */
///@{
using file_descriptor_t = std::FILE*;
using file_offset_t = std::int64_t;
using file_size_t = std::uint64_t;
///@}


/** @name File operations.
 * @brief A minimal set of file operations.
 *
 * Incapsulates the details *cstdio* API for a set of file operations neccessary
 * for sendfile_t class implementation.
 */
///@{

//! Get file descriptor which stands for null.
[[nodiscard]]
constexpr file_descriptor_t null_file_descriptor(){ return {}; }

//! Open file.
/*!
 * @note
 * It uses `fopen_s` if the compiler is VC++.
 *
 * @note
 * It's expected that @a file_path contains names in ANSI encoding
 * on Windows platform.
 */
[[nodiscard]]
inline file_descriptor_t
open_file( const char * file_path )
{ __builtin_trap() /* STUB: not implemented */; }

/*!
 * @brief Helper function that accepts std::filesystem::path.
 *
 * @note
 * It uses `_wfopen_s` if the compiler is VC++.
 *
 * @note
 * It's expected that @a file_path contains names in ANSI encoding
 * on Windows platform.
 *
 * @since v.0.7.1
 */
[[nodiscard]]
inline file_descriptor_t
open_file( const std::filesystem::path & file_path )
{ __builtin_trap() /* STUB: not implemented */; }

//! Get file size.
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
