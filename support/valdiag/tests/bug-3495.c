/* bug-3495.c

   Enumeration constants stay in scope in the symbol table after the end of
   their block. A declaration of the same name in a later block, after a
   declaration that follows a statement, was rejected as a duplicate symbol.
   A second declaration of the name in the scope of the first one is an error.
 */

volatile int g;

#ifdef TEST1
/* The code of the bug report. */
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
