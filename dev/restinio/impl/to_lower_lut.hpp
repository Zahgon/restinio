#include <restinio/compiler_features.hpp>

#pragma once

namespace restinio
{

namespace impl
{

template< typename C >
[[nodiscard]]
const C * to_lower_lut()
{ __builtin_trap() /* STUB: not implemented */; }

[[nodiscard]]
inline char
to_lower_case( char ch )
{ __builtin_trap() /* STUB: not implemented */; }

[[nodiscard]]
inline char
to_lower_case( unsigned char ch )
{ __builtin_trap() /* STUB: not implemented */; }

} /* namespace impl */

} /* namespace restinio */

