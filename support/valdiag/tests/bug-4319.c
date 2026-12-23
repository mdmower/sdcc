/* bug-4319.c

   ckd_mul() gave warning 244 (pointer types incompatible) for each result
   type other than unsigned long. Its association for two unsigned long
   operands passed the pointer to a function for an unsigned long result,
   and sdcc checks that call also when the operands have other types.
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
