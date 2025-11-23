/* Minimal compiler.h shim for WINC1500 driver compatibility
 * This file provides minimal definitions expected by WINC1500 headers
 * when building without Atmel/ASF toolchain headers present.
 * It intentionally stays small: includes standard fixed-width types
 * and size_t, and defines common inline macros as no-ops.
 */
#ifndef COMPILER_H_INCLUDED
#define COMPILER_H_INCLUDED

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

/* Provide a portable INLINE macro if not provided by compiler headers */
#ifndef INLINE
# if defined(__cplusplus)
#  define INLINE static inline
# else
#  define INLINE static inline
# endif
#endif

/* Provide attribute macros as empty fallbacks when not available */
#ifndef __always_inline
# define __always_inline inline
#endif

#endif /* COMPILER_H_INCLUDED */
