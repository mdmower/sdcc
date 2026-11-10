/* bug-4326.c
   Pass a struct by value through a one-byte or generic pointer in
   a stack slot while r0 and r1 are both live on mcs51 with
   --stack-auto, checking that saving a pointer register in B does
   not corrupt another argument of the same call.
 */

#include <testfwk.h>

/* pdk13 and pdk14 lack sufficient memory; mcs51 with --xstack does
   not support pushing a struct argument read through a pointer. */
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !defined(__SDCC_USE_XSTACK)

/* On mcs51 with --stack-auto, stack addresses are one-byte __data pointers. */
#if defined(__SDCC_mcs51) && defined(__SDCC_STACK_AUTO)
#define STACK_PTR __data
#else
#define STACK_PTR
#endif

struct S
{
  unsigned char m[3];
};

static unsigned char
pick (unsigned char STACK_PTR *p, struct S y)
{
  return *p + y.m[2];
}

static void
genericPointer (struct S *g, struct S *h)
{
  struct S a;
  struct S r;
  int condition;
  unsigned char i;

  for (i = 0; i < sizeof a.m; ++i)
    a.m[i] = 10 + i;

  for (condition = 0; condition < 2; ++condition)
    {
      r = condition ? a : *g;
      ASSERT (r.m[2] == (condition ? 12 : 32));
      ASSERT (a.m[2] == 12);
      ASSERT (pick (&a.m[2], *g) == 12 + 32);
      ASSERT (pick (&a.m[2], *h) == 12 + 52);
    }
}
#endif

/* Pass a struct through a stack-slot pointer while r0 and r1 hold &a.m[2] and &r.m[2]. */
void
testNearPointer (void)
{
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !defined(__SDCC_USE_XSTACK)
  struct S a;
  struct S b;
  struct S r;
  int condition;
  unsigned char i;

  for (i = 0; i < sizeof a.m; ++i)
    {
      a.m[i] = 10 + i;
      b.m[i] = 30 + i;
    }

  for (condition = 0; condition < 2; ++condition)
    {
      r = condition ? a : b;
      ASSERT (r.m[2] == (condition ? 12 : 32));
      ASSERT (a.m[2] == 12);
      ASSERT (pick (&a.m[2], condition ? a : b) == 12 + (condition ? 12 : 32));
    }
#endif
}

/* Pass a struct through stack-slot generic pointers in genericPointer(). */
void
testGenericPointer (void)
{
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !defined(__SDCC_USE_XSTACK)
  struct S b;
  struct S c;
  unsigned char i;

  for (i = 0; i < sizeof b.m; ++i)
    {
      b.m[i] = 30 + i;
      c.m[i] = 50 + i;
    }
  genericPointer (&b, &c);
#endif
}
