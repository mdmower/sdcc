/* bug-4155.c

   Check diagnostics for converting integers to generic object pointers.
   Explicit casts from uintptr_t (including pointer round trips) produce no
   warning, casts from smaller integer types warn on mcs51, and implicit
   conversions warn on every port.
 */

#include <stdint.h>

#ifdef TEST1
void *f (uintptr_t u)
{
  return (void *)u;
}
#endif

#ifdef TEST2
uintptr_t g (void *p)
{
  return (uintptr_t)(void *)(uintptr_t)p;
}
#endif

#ifdef TEST3
/* On mcs51, unsigned char lacks room for a generic pointer's storage byte. */
void *h (unsigned char c)
{
  return (void *)c; /* WARNING(SDCC_mcs51) */
}
#endif

#ifdef TEST4
/* Converting uintptr_t to void * without a cast produces a warning. */
void *i (uintptr_t u)
{
  return u; /* WARNING(SDCC) */ /* IGNORE(GCC) */
}
#endif
