/*
 * RESTinio
 */

/*!
 * @file
 * @brief An implementation of checker for UTF-8 sequences.
 *
 * @since v.0.6.5
 */

#pragma once

#include <restinio/compiler_features.hpp>

#include <cstdint>

namespace restinio
{

namespace utils
{

//
// utf8_checker_t
//

/*!
 * @brief Helper class for checking UTF-8 byte sequence during parsing
 * URI or incoming byte stream.
 */
class utf8_checker_t
{
	//! Enumeration of all possible checker states.
	enum class state_t
	{
		wait_first_byte,
		wait_second_of_two,
		wait_second_of_three,
		wait_second_of_four,
		wait_third_of_three,
		wait_third_of_four,
		wait_fourth_of_four,
		invalid,
	};

	//! The current UNICODE symbol.
	/*!
	 * Contains a valid value only if some bytes were successfully
	 * processed by process_byte() and the current state is
	 * wait_first_byte.
	 */
	std::uint32_t m_current_symbol = 0u;

	//! The current state of the checker.
	state_t m_state{ state_t::wait_first_byte };

	void
	on_first_byte( std::uint8_t byte ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

	void
	on_second_of_two( std::uint8_t byte ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

	void
	on_second_of_three( std::uint8_t byte ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

	void
	on_second_of_four( std::uint8_t byte ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

	void
	on_third_of_three( std::uint8_t byte ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

	void
	on_third_of_four( std::uint8_t byte ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

	void
	on_fourth_of_four( std::uint8_t byte ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

public:
	utf8_checker_t() = default;

	/*!
	 * Checks another byte.
	 *
	 * @note
	 * The actual value of the current symbol can be obtained only if
	 * process_byte() returns `true` and the subsequent call to
	 * finalized() returns `true`:
	 *
	 * @code
	 * utf8checker_t checker;
	 * for( const auto ch : some_string )
	 * {
	 * 	if( checker.process_byte() )
	 * 	{
	 * 		if( checker.finalized() )
	 * 			process_unicode_symbol( checker.current_symbol() );
	 * 	}
	 * 	else
	 * 	{
	 * 		... // Invalid sequence found!
	 * 		break;
	 * 	}
	 * }
	 * @endcode
	 *
	 * @retval true if the sequence is still valid and the next byte
	 * can be given to the next call to process_byte().
	 *
	 * @retval false if the sequence is invalid an there is no sense
	 * to continue call process_byte().
	 */
	[[nodiscard]]
	bool
	process_byte( std::uint8_t byte ) noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

	/*!
	 * @return true if the current sequence finalized.
	 */
	[[nodiscard]]
	bool
	finalized() const noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

	/*!
	 * Return the object into the initial state.
	 */
	void
	reset() noexcept
	{ __builtin_trap() /* STUB: not implemented */; }

	/*!
	 * Get the collected value of the current symbol.
	 *
	 * @note
	 * It returns the actual value only if:
	 *
	 * - some bytes were successfully feed into process_byte();
	 * - finalized() returns `true`.
	 */
	[[nodiscard]]
	std::uint32_t
	current_symbol() const noexcept { __builtin_trap() /* STUB: not implemented */; }
};

} /* namespace utils */

} /* namespace restinio */

