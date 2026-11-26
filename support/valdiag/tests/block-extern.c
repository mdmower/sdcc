/* block-extern.c

   Diagnostics for block-scope extern object declarations: sizeof on an
   unsized block-scope redeclaration of a sized file-scope array compiles,
   used block-scope redeclarations emit no diagnostics, and unused
   block-scope declarations still trigger the unreferenced-variable
   warning.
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
