/* bug-3495.c

   Reusing the name of a block-scope enumeration constant in a later block
   after an intervening declaration is valid, both as another enumeration
   constant and as an object. Redeclaring the name within the constant's
   own scope must be rejected.
 */

volatile int g;

#ifdef TEST1
/* Two blocks separated by a declaration reuse an enum constant name. */
void dummy123 (void)
{
  { enum { BLA = 2 }; };
  volatile int a = 3;
  { enum { BLA = 2 }; };
}
#endif

#ifdef TEST2
int f (void)
{
  int r;

  { enum { BLA = 4 }; r = BLA; }
  volatile int a = 3;
  { int BLA = 5; r += BLA; }

  return r + a;
}
#endif

#ifdef TEST3
int f (void)
{
  enum { BLA = 1 }; /* IGNORE */
  g = 1;
  enum { BLA = 2 }; /* ERROR */

  return BLA;
}
#endif

#ifdef TEST4
int f (void)
{
  enum { BLA = 1 }; /* IGNORE */
  g = 1;
  int BLA = 2; /* ERROR */

  return BLA; /* IGNORE */
}
#endif

#ifdef TEST5
int f (void)
{
  { enum { BLA = 1 }; }
  volatile int a = 3;
  {
    enum { BLA = 1 }; /* IGNORE */
    g = 1;
    int BLA = 2; /* ERROR */

    return BLA + a; /* IGNORE */
  }
}
#endif
