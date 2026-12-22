/* bug-4145-2.c
   Check that expressions combining a C23 constexpr object with a run-time
   value are rejected in constant-expression contexts, while typeof and
   auto declarations from those expressions compile without diagnostics.
 */

#ifdef __SDCC
#pragma std_c23
#endif

#ifdef TEST1
int f (int x)
{
  constexpr int c = 3;
  enum { E = x + c }; /* ERROR */
  return E;
}
#endif

#ifdef TEST2
int f (int x)
{
  constexpr int c = 3;
  struct s
  {
    int a;
    int b : x + c; /* ERROR */
  };
  return x;
}
#endif

#ifdef TEST3
int f (int x)
{
  constexpr int c = 3;
  static_assert (x ? 4 : c); /* ERROR */
  return x;
}
#endif

#ifdef TEST4
int f (int x)
{
  constexpr int c = 3;
  typeof (x + c) y = x;
  auto z = x ? 4 : c;
  y += c;
  z++;
  return y + z + sizeof (typeof (x + c));
}
#endif
