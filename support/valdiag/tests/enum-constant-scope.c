/* enum-constant-scope.c

   Checks that using an enumeration constant after its block ends, in a
   later function, or after a function declarator's parameter list is
   rejected, while uses within scope (including around a shadowing nested
   block) compile.
 */

#ifdef TEST1
int f (void)
{
  int r;

  { enum { EA = 2 }; r = EA; }
  { { r += EA; } } /* ERROR */

  return r;
}
#endif

#ifdef TEST2
int f1 (void)
{
  enum { EA = 2 };

  return EA;
}

int f2 (void)
{
  { return EA; } /* ERROR */
}
#endif

#ifdef TEST3
int f (void)
{
  int (*fp) (enum { EA = 2 } x) = 0;

  { return fp ? EA : 0; } /* ERROR */
}
#endif

#ifdef TEST4
int f (void)
{
  enum { EA = 2 };
  int r = EA;

  { r += EA; { enum { EA = 3 }; r += EA; } r += EA; }
  r++;
  int s = EA;

  return r + s;
}
#endif
