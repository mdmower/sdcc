/* bug-4352.c

   Check diagnostics and result qualification for &* on arrays whose
   elements carry _Optional.
 */

#ifndef __SDCC
#define _Optional
#endif

struct s
{
  char a[3];
};

#ifdef TEST1
/* Accesses guarded by a null check produce no diagnostic. */
char *guarded (_Optional struct s *p)
{
  if (p)
    return &*p->a;
  return 0;
}

char *guarded_array (_Optional char (*p)[3])
{
  if (p)
    return &**p;
  return 0;
}
#endif

#ifdef TEST2
/* Unguarded member access warns about a possible null dereference. */
char *unguarded (_Optional struct s *p)
{
  return &*p->a; /* WARNING(SDCC) */
}
#endif

#ifdef TEST3
/* The resulting pointer retains const and drops _Optional. */
void qualified (_Optional const struct s *p)
{
  _Static_assert (_Generic (&*p->a, const char *: 1, default: 0),
                  "&* on an array member changed its qualification");
}
#endif
