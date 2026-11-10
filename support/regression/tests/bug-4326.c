/* bug-4326.c
   A struct argument that the mcs51 code generator pushes by reading it
   through a pointer in a stack slot, with --stack-auto and with r0 and r1
   both in use. The code generator saved one of the two registers in B and
   then overwrote B, with the other register or with the type byte of a
   generic pointer. The register then got a wrong value back, and the pointer
   argument of the same call was wrong.
 */

#include <testfwk.h>

/* pdk13 and pdk14 lack the memory. With --xstack, the mcs51 code generator
   does not push a struct argument that it reads through a pointer. */
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) && !defined(__SDCC_USE_XSTACK)

/* With --stack-auto, mcs51 has one-byte pointers to objects on the stack. */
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

/* The address of the conditional expression's value is in a stack slot, and
   r0 and r1 have the addresses of a.m[2] and r.m[2]. */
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

/* The generic pointers g and h of genericPointer() are in stack slots. */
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
