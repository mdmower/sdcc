/* enum-constant-parameter.c

   Check scoping and redeclaration diagnostics for enumeration constants
   declared in function parameter lists. Uses in the function body and
   shadowing in nested blocks are valid; redeclarations in the parameter
   list or outermost body block, and uses after a non-defining prototype,
   must be diagnosed.
 */

volatile int g;

#ifdef TEST1
int f (enum { PA = 3 } x)
{
  return PA + x;
}
#endif

#ifdef TEST2
int f (enum { PA = 3 } x) /* IGNORE */
{
  enum { PA = 4 } y = PA; /* ERROR */

  return y + x;
}
#endif

#ifdef TEST3
int f (enum { PA = 3 } x) /* IGNORE */
{
  g = 1;
  enum { PA = 4 } y = PA; /* ERROR */

  return y + x;
}
#endif

#ifdef TEST4
int f (enum { PA = 3 } x) /* IGNORE */
{
  int PA = 4; /* ERROR */

  return PA + x; /* IGNORE */
} /* IGNORE */
#endif

#ifdef TEST5
int f (enum { PA = 3 } x)
{
  { enum { PA = 4 } y = PA; x += y; }
  g = 1;
  { int PA = 5; x += PA; }

  return PA + x;
}
#endif

#ifdef TEST6
/* In a non-defining declaration, PA is scoped to the prototype only. */
int f (enum { PA = 3 } x);

int h (void)
{
  return PA; /* ERROR */
}
#endif

#ifdef TEST7
int f (enum { PA = 3 } x, int PA) /* ERROR */
{ /* IGNORE */
  return PA + x;
}
#endif
