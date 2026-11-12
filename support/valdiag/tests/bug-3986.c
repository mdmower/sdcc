/* bug-3986.c

   Check warning 158 (overflow in implicit constant conversion) for
   constant sums, differences, and left shifts assigned or passed to
   signed and unsigned char, and for bitwise and unary-minus operations
   involving folded bool literals.
 */

volatile unsigned char u;
volatile signed char s;

void g (unsigned char c);

#ifdef TEST1
/* Constant sums and differences within the target char range. */
unsigned char i = 30 * 8 - 1;

void f (void)
{
  unsigned char foo = 30 * 8 - 1;

  u = foo;
  u = 30 * 8;
  u = 30 * 8 - 1;
  u = 240 - 1;
  u = 256 - 1;
  u = 127 + 1;
  u = 200 + 55;
  u = 100000 - 99800;
  u = 100L + 100L;
  u = 1 ? 240 - 1 : 0;
  s = 1 * 5 - 2 * 5;
  s = 100 + 27;
  s = 0 - 128;
  s = -127 - 1;
  g (30 * 8 - 1);
}
#endif

#ifdef TEST2
/* Constant sums and differences outside the target char range. */
void f (void)
{
  u = 200 + 100;        /* WARNING(SDCC) */ /* IGNORE(GCC) */
  u = 255 + 1;          /* WARNING(SDCC) */ /* IGNORE(GCC) */
  u = 20 * 10 + 10 * 10;/* WARNING(SDCC) */ /* IGNORE(GCC) */
  u = 0 - 1;            /* WARNING(SDCC) */ /* IGNORE(GCC) */
  s = 100 + 100;        /* WARNING(SDCC) */ /* IGNORE(GCC) */
  s = 127 + 1;          /* WARNING(SDCC) */ /* IGNORE(GCC) */
  s = 0 - 129;          /* WARNING(SDCC) */ /* IGNORE(GCC) */
  s = -127 - 2;         /* WARNING(SDCC) */ /* IGNORE(GCC) */
}
#endif

#ifdef TEST3
/* Constant left shifts within the target char range. */
void f (void)
{
  u = 1 << 7;
  u = 3 << 6;
  u = 239 << 0;
  u = (1 << 7) | 1;
  u = (1 << 8) - 1;
  s = 1 << 6;
  g (1 << 7);
}
#endif

#ifdef TEST4
/* Constant left shifts outside the target char range. */
void f (void)
{
  u = 1 << 8;           /* WARNING(SDCC) */ /* IGNORE(GCC) */
  u = 3 << 7;           /* WARNING(SDCC) */ /* IGNORE(GCC) */
  s = 1 << 7;           /* WARNING(SDCC) */ /* IGNORE(GCC) */
}
#endif

#ifdef TEST5
/* Folded 0 and 1 constants take type bool. Check bitwise operations
   pairing a bool constant with an unsigned char constant, and unary
   negation of a bool constant. */
void f (void)
{
  u = (1 << 7) | (1 << 0);
  u = ((unsigned char) 1 << 7) | ((unsigned char) 1 << 0);
  u = (unsigned char) 0x80 | (2 - 1);
  u = (unsigned char) 0x80 ^ (1 + 0);
  u = (unsigned char) 0x80 | ((unsigned char) 1 - (unsigned char) 1);
  s = -(2 - 1);
  s = -(1 << 0);
  s = -(1 * 1);
}
#endif
