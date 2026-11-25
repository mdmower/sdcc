/* block-extern-const.c

   Declarations with extern in a block declare objects with static storage
   duration, as declarations at file scope do. The warning for objects in
   read-only code memory that are not const applies to both.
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

/* Const objects do not get the warning. */
#ifdef TEST2
extern const unsigned char atFileScope[4];

unsigned char
f (void)
{
  extern const unsigned char inBlock[4];

  return atFileScope[1] + inBlock[2];
}
#endif
