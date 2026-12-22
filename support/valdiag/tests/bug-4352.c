/* bug-4352.c

   The operators &* on an array that is reached through a pointer to an
   _Optional type got error 36. The result is the pointer that the array
   converts to, and that conversion removes _Optional.
 */

#ifndef __SDCC
#define _Optional
#endif

struct s
{
  char a[3];
};

#ifdef TEST1
/* A null guard makes the access to the member safe. */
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
/* Without a guard, the access to the member keeps its diagnostic. */
char *unguarded (_Optional struct s *p)
{
  return &*p->a; /* WARNING(SDCC) */
}
#endif

#ifdef TEST3
/* The pointer keeps const and does not point to an _Optional type. */
void qualified (_Optional const struct s *p)
{
  _Static_assert (_Generic (&*p->a, const char *: 1, default: 0),
                  "&* on an array member changed its qualification");
}
#endif
