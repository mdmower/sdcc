/* block-extern-const.c

   Check that non-const extern declarations in read-only code space
   trigger a warning at block scope as well as at file scope, while
   const declarations compile cleanly.
 */

unsigned char f (void);

#ifdef TEST1
#ifdef __SDCC_mcs51
extern __code unsigned char atFileScope[4]; /* WARNING(SDCC_mcs51) */

unsigned char
f (void)
{
  extern __code unsigned char inBlock[4]; /* WARNING(SDCC_mcs51) */

  return atFileScope[1] + inBlock[2];
}
#endif
#endif

/* Const declarations compile without a diagnostic. */
#ifdef TEST2
extern const unsigned char atFileScope[4];

unsigned char
f (void)
{
  extern const unsigned char inBlock[4];

  return atFileScope[1] + inBlock[2];
}
#endif
