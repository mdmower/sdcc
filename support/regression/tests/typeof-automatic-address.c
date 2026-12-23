/* typeof-automatic-address.c
   typeof and auto (C23) with the address of an automatic object. The parser
   gives the pointer its type before the function's objects are allocated.
   The pointer needs the address space of the object. For mcs51 that is the
   memory of the model, or the stack in a reentrant function.
 */

#include <testfwk.h>

#ifdef __SDCC
#pragma std_c23
#elif __STDC_VERSION__ < 202311L
/* GCC and clang infer a type with __auto_type before C23 */
#define auto __auto_type
#endif

struct pair
{
  unsigned char a;
  int b;
};

static int value = 5;
static int zero = 0; /* a pointer plus zero is not a constant for the optimizer */
static int global;

static int
get (int *q)
{
  return *q;
}

static void
set (int *q, int n)
{
  *q = n;
}

void
testVariable (void)
{
  int x = value;
  auto p = &x;
  typeof (&x) q = &x;
  typeof (&x) r;
  char size[sizeof (&x)];

  r = &x;
  p += zero;
  q += zero;
  r += zero;
  ASSERT (sizeof (p) == sizeof (&x));
  ASSERT (sizeof (q) == sizeof (&x));
  ASSERT (sizeof (r) == sizeof (&x));
  ASSERT (sizeof (size) == sizeof (&x));
  ASSERT (*p == 5 && get (q) == 5);
  set (p, 7);
  ASSERT (x == 7 && *q == 7);
  *q = 9;
  ASSERT (x == 9 && get (p) == 9 && *r == 9);
}

void
testSubobject (void)
{
  int a[2] = {17, value};
  struct pair s = {17, value};
  auto pa = a;
  auto pe = &a[1];
  typeof (&s.b) pm = &s.b;

  pa += zero;
  pe += zero;
  pm += zero;
  ASSERT (sizeof (pe) == sizeof (&a[1]));
  ASSERT (sizeof (pm) == sizeof (&s.b));
  ASSERT (pa[0] == 17 && *pe == 5 && get (pm) == 5);
  pa[0] = 9;
  set (pe, 7);
  *pm = 8;
  ASSERT (a[0] == 9 && a[1] == 7 && s.b == 8);
}

void
testBlock (void)
{
  int x = value;
  auto y = value;

  {
    auto p = &x;        /* an object of the outer block */
    typeof (&y) q = &y; /* an object that auto declares */

    p += zero;
    q += zero;
    ASSERT (sizeof (p) == sizeof (&x));
    ASSERT (sizeof (q) == sizeof (&y));
    set (p, 7);
    *q = 8;
  }
  ASSERT (x == 7 && y == 8);
}

void
testLiteral (void)
{
  auto p = &(int) {value};
  typeof (&(int) {value}) q = &(int) {value};
  auto pa = (int []) {17, value};

  p += zero;
  q += zero;
  pa += zero;
  ASSERT (sizeof (p) == sizeof (&(int) {value}));
  ASSERT (sizeof (q) == sizeof (&(int) {value}));
  ASSERT (*p == 5 && get (q) == 5 && pa[0] == 17 && pa[1] == 5);
  set (p, 7);
  *q = 8;
  pa[1] = 9;
  ASSERT (get (p) == 7 && get (q) == 8 && get (pa + 1) == 9);
}

/* The automatic objects of a reentrant function are on the stack. */
static int
reentrant (int n) __reentrant
{
  int x = n;
  auto p = &x;
  typeof (&x) q = &x;
  auto l = &(int) {n};

  p += zero;
  q += zero;
  l += zero;
  if (sizeof (p) != sizeof (&x) || sizeof (q) != sizeof (&x) || sizeof (l) != sizeof (&x))
    return -1;
  set (p, *p + 1);
  *q += *l;
  return x;
}

/* A function with a variable argument list is reentrant. */
static int
variable (int n, ...)
{
  int x = n;
  auto p = &x;

  p += zero;
  if (sizeof (p) != sizeof (&x))
    return -1;
  set (p, *p + 1);
  return x;
}

/* With --xstack, a parameter is on the external stack, and the type of its
   address in typeof and auto is still a near pointer, so sdcc reports error
   47 for the two declarations. */
#ifndef __SDCC_USE_XSTACK
static int
parameter (char c, int x)
{
  auto p = &x;
  typeof (&x) q = &x;

  p += zero;
  q += zero;
  if (sizeof (p) != sizeof (&x) || sizeof (q) != sizeof (&x))
    return -1;
  set (p, *p + c);
  *q += 1;
  return x;
}
#endif

void
testFunction (void)
{
  ASSERT (reentrant (5) == 11);
  ASSERT (variable (5) == 6);
#ifndef __SDCC_USE_XSTACK
  ASSERT (parameter (1, 5) == 7);
#endif
}

/* Each caller of an inline function allocates the function's objects. */
static inline int
inlined (int n)
{
  int x = n;
  auto p = &x;
  typeof (&(int) {n}) l = &(int) {n};

  p += zero;
  l += zero;
  set (p, *p + 1);
  *l += *p;
  return x + get (l);
}

static int
reentrantCaller (int n) __reentrant
{
  return inlined (n);
}

void
testInline (void)
{
  ASSERT (inlined (5) == 17);
  ASSERT (reentrantCaller (5) == 17);
}

/* typeof gives a type and not the place of its operand. */
void
testTypeof (void)
{
  register int r = value;
  typeof (r) x = r;
  typeof (global) y = value;
  auto p = &x;
  auto q = &y;
#ifndef __SDCC_STACK_AUTO
  __data typeof (x) d = value;
  auto pd = &d;

  pd += zero;
  ASSERT (sizeof (pd) == sizeof (&d));
  ASSERT (get (pd) == 5);
  *pd = 6;
  ASSERT (d == 6);
#endif

  p += zero;
  q += zero;
  ASSERT (sizeof (p) == sizeof (&x));
  ASSERT (sizeof (q) == sizeof (&y));
  set (p, 7);
  *q = 8;
  ASSERT (x == 7 && y == 8 && get (p) == 7 && get (q) == 8);
}
