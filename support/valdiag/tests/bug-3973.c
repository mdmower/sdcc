/* bug-3973.c

   Check static data initializers that cast a string literal. Bit-fields
   and float objects cannot hold an address and must be rejected, while
   plain integer objects accept the literal's address.
 */

#include <stdint.h>

#ifdef TEST1
struct bf
{
  unsigned int a : 4;
  unsigned int b : 12;
};

const struct bf s = { 1, (unsigned int)"AB" }; /* ERROR */
#endif

#ifdef TEST2
const float f = (float)"CD"; /* ERROR */
#endif

#ifdef TEST3
const uintptr_t u = (uintptr_t)"EF";
uintptr_t v = (uintptr_t)"GH";
#endif
