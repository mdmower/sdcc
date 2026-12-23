/* bug-4319.c

   Check that ckd_mul() compiles without diagnostics for result types other
   than unsigned long, covering unsigned char operands, mixed int and
   unsigned long operands, and two unsigned long operands.
 */

#ifdef __SDCC
#pragma std_c23
#include <stdckdint.h>
#endif

typedef int nonempty_translation_unit;

#ifdef TEST1
#ifdef __SDCC
_Bool f (unsigned char *r, unsigned char a, unsigned char b)
{
  return ckd_mul (r, a, b);
}
#endif
#endif

#ifdef TEST2
#ifdef __SDCC
_Bool g (int *r, int a, unsigned long b)
{
  return ckd_mul (r, a, b);
}
#endif
#endif

#ifdef TEST3
#ifdef __SDCC
_Bool h (long *r, unsigned long a, unsigned long b)
{
  return ckd_mul (r, a, b);
}
#endif
#endif
