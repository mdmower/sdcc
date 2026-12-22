/* bug-4352.c
   The operators &* on an array that is reached through a pointer to an
   _Optional type got error 36. The parser removes _Optional from the type
   of the operand of &* with a cast, and it also did that for an array.
 */

#include <testfwk.h>

#ifndef __SDCC // todo, enable for host compilers once there is a way to check for _Optional support.
#define _Optional
#endif

struct member
{
  char c;
  char a[3];
};

struct flexible
{
  char c;
  char a[];
};

static struct member sm = {1, {2, 3, 4}};
static char buf[3] = {5, 6, 7};

static char *
ofMember (_Optional struct member *p)
{
  if (p)
    return &*p->a;
  return 0;
}

static char *
ofFlexible (_Optional struct flexible *p)
{
  if (p)
    return &*p->a;
  return 0;
}

static const char *
ofConstMember (_Optional const struct member *p)
{
  if (p)
    return &*p->a;
  return 0;
}

static char *
ofArray (_Optional char (*p)[3])
{
  if (p)
    return &**p;
  return 0;
}

static char
sum (_Optional struct member *p)
{
  if (!p)
    return 0;
  return (&*p->a)[2] + *(&*p->a + 1);
}

void
testBug (void)
{
  _Optional struct member *pm = &sm;
  _Optional const struct member *pc = &sm;

  ASSERT (ofMember (&sm) == sm.a);
  ASSERT (*ofMember (&sm) == 2);
  ASSERT (ofMember (0) == 0);

  ASSERT (ofFlexible ((struct flexible *)buf) == buf + 1);
  ASSERT (ofFlexible (0) == 0);

  ASSERT (ofConstMember (&sm) == sm.a);

  ASSERT (ofArray (&buf) == buf);
  ASSERT (ofArray (0) == 0);

  ASSERT (sum (&sm) == 7);
  ASSERT (sum (0) == 0);

  ASSERT (_Generic (&*pm->a, char *: 1, default: 0));
  ASSERT (_Generic (&*pc->a, const char *: 1, default: 0));
}
