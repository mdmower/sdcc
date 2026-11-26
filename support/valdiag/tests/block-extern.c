/* block-extern.c

   A declaration with extern in a block declares the object of the
   declaration at file scope. The array has the length of the declaration at
   file scope in the block too, and the warning for a variable without a
   reference is for block declarations that the function does not use.
 */

#ifdef TEST1
unsigned char table[4];

unsigned char
f (void)
{
  extern unsigned char table[];

  return sizeof (table);
}
#endif

#ifdef TEST2
unsigned char counter;

unsigned char
f (void)
{
  counter = 5;
  {
    extern unsigned char counter;

    counter++;
  }

  return counter;
}
#endif

#ifdef TEST3
unsigned char counter;

unsigned char
f (void)
{
  extern unsigned char counter;

  return 1; /* WARNING(SDCC) */
}
#endif
