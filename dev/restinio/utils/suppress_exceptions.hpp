/*
 * RESTinio
 */

/*!
 * @file
 * @brief Utilities for suppressing exceptions from some code block.
 *
 * @since v.0.6.0
 */

#pragma once

#include <restinio/impl/include_fmtlib.hpp>

#include <restinio/null_logger.hpp>

#include <exception>

namespace restinio
{

namespace utils
{

//
// Wrappers for logging with suppressing of exceptions.
//

template< typename Logger, typename Message_Builder >
void
log_trace_noexcept( Logger && logger, Message_Builder && builder ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

template< typename Message_Builder >
void
log_trace_noexcept( null_logger_t &, Message_Builder && ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

template< typename Logger, typename Message_Builder >
void
log_info_noexcept( Logger && logger, Message_Builder && builder ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

template< typename Message_Builder >
void
log_info_noexcept( null_logger_t &, Message_Builder && ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

template< typename Logger, typename Message_Builder >
void
log_warn_noexcept( Logger && logger, Message_Builder && builder ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

template< typename Message_Builder >
void
log_warn_noexcept( null_logger_t &, Message_Builder && ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

template< typename Logger, typename Message_Builder >
void
log_error_noexcept( Logger && logger, Message_Builder && builder ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

template< typename Message_Builder >
void
log_error_noexcept( null_logger_t &, Message_Builder && ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

/*!
 * @brief Helper function for execution a block of code with
 * suppression of any exceptions raised inside that block.
 *
 * Exceptions caught are logged via \a logger. Exceptions thrown during
 * this logging are suppressed.
 *
 * @since v.0.6.0
 */
template<
	typename Logger,
	typename Lambda >
void suppress_exceptions(
	//! Logger to be used.
	Logger && logger,
	//! Description of the block of code.
	//! Will be used for logging about exceptions caught.
	const char * block_description,
	//! Block of code for execution.
	Lambda && lambda ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }

/*!
 * @brief Helper function for execution a block of code with
 * suppression of any exceptions raised inside that block.
 *
 * All exceptions are simply intercepted. Nothing is logged in the
 * case of an exception thrown.
 *
 * @since v.0.6.0
 */
template< typename Lambda >
void suppress_exceptions_quietly( Lambda && lambda ) noexcept
{ __builtin_trap() /* STUB: not implemented */; }


} /* namespace utils */

} /* namespace restinio */

