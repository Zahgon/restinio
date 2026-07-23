/*
	restinio
*/

/*!
	Sendfile routine definitions (win implementation).

	@since v.0.4.3
*/

#pragma once

//eao197: this code has to be uncommented to check the default
//implementation of sendfile operation.
//#if defined(RESTINIO_ASIO_HAS_WINDOWS_OVERLAPPED_PTR)
//#undef RESTINIO_ASIO_HAS_WINDOWS_OVERLAPPED_PTR
//#endif

#if defined(RESTINIO_ASIO_HAS_WINDOWS_OVERLAPPED_PTR)

#include <cstdio>

namespace restinio
{

/** @name Aliases for sendfile operation.
 */
///@{
using file_descriptor_t = HANDLE;
using file_offset_t = std::uint64_t;
using file_size_t = std::uint64_t;
///@}

/** @name File operations.
 * @brief A minimal set of file operations.
 *
 * Incapsulates details of windows API for a set of file operations neccessary
 * for sendfile_t class implementation.
 */
///@{
//! Get file descriptor which stands for null.
[[nodiscard]]
inline file_descriptor_t null_file_descriptor(){ __builtin_trap() /* STUB: not implemented */; }

//! Open file.
[[nodiscard]]
inline file_descriptor_t
open_file( const char * file_path )
{ __builtin_trap() /* STUB: not implemented */; }

/*!
 * @brief Version of %open_file that accepts std::filesystem::path.
 *
 * @attention
 * It uses std::filesystem::path::wstring() to get the file name and
 * calls CreateFileW. We assume that @a file_path contains a valid
 * file name constructed from a wide-char string or from utf-8 string
 * literal (as `const std::char8_t[N]` in C++20). Or @a file_path is
 * specified as a narrow string, but it can be automatically converted
 * to wide-string in the current code page.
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

#else // #if defined(RESTINIO_ASIO_HAS_WINDOWS_OVERLAPPED_PTR)

#include <restinio/sendfile_defs_default.hpp>

#endif // #if defined(RESTINIO_ASIO_HAS_WINDOWS_OVERLAPPED_PTR)
