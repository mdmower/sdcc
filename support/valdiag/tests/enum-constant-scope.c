/* enum-constant-scope.c

   The enumeration constants of a block are not visible after the end of the
   block, and those of a function declarator in a block are not visible after
   its parameter list.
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
