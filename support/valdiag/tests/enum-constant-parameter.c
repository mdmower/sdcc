/* enum-constant-parameter.c

   An enumeration constant that the parameter list of a function definition
   declares has the scope of the function body. A second declaration of its
   name in the outermost block of the body is an error, and one in a nested
   block is not.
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
/* The constant of a function declaration has the scope of the prototype. */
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
