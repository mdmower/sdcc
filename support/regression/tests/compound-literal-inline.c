/* compound-literal-inline.c
   Compound literals inside declaration initializers and nested initializer
   lists of inline functions must be initialized in every inlined copy as well
   as in an external definition triggered by a later extern declaration.
 */

#include <testfwk.h>

struct pt
{
  int x;
  int y;
};

struct outer
{
  struct pt *p;
  int z;
};

static inline int
sumPair (int a)
{
  struct pt *p = &(struct pt) {a, a + 1};

  return p->x + p->y;
}

static int
sumPair1 (int a)
{
  return sumPair (a);
}

static inline int
scalar (int a)
{
  int *p = &(int) {a + 1};

  return *p;
}

static int
scalar1 (int a)
{
  return scalar (a);
}

static inline int
array (int a)
{
  int *p = (int []) {a, a + 1, a + 2};

  return p[0] + p[2];
}

static int
array1 (int a)
{
  return array (a);
}

/* Compound literal is a const array with constant elements. */
static inline unsigned char
constants (unsigned char i)
{
  const unsigned char *t = (const unsigned char []) {3, 1, 4};

  return t[i];
}

static unsigned char
constants1 (unsigned char i)
{
  return constants (i);
}

/* Compound literal initializes a declaration inside an if block. */
static inline int
innerBlock (int a)
{
  int r = 0;

  if (a)
    {
      int *p = &(int) {a + 2};

      r = *p;
    }
  return r;
}

static int
innerBlock1 (int a)
{
  return innerBlock (a);
}

/* Compound literal initializes a declaration in a for-loop header. */
static inline int
forDeclaration (int a)
{
  int sum = 0;

  for (int *p = &(int) {a}; *p < a + 3; ++*p)
    sum += *p;
  return sum;
}

static int
forDeclaration1 (int a)
{
  return forDeclaration (a);
}

void
testDeclaration (void)
{
  ASSERT (sumPair1 (3) == 7);
  ASSERT (sumPair1 (10) == 21);
  ASSERT (scalar1 (4) == 5);
  ASSERT (array1 (5) == 12);
  ASSERT (constants1 (2) == 4);
  ASSERT (innerBlock1 (4) == 6);
  ASSERT (innerBlock1 (0) == 0);
  ASSERT (forDeclaration1 (5) == 18);
}

static inline int
nested (int a)
{
  struct outer o = {&(struct pt) {a, a * 2}, a + 5};

  return o.p->x + o.p->y + o.z;
}

static int
nested1 (int a)
{
  return nested (a);
}

static inline int
nestedStatement (int a)
{
  struct outer *o;

  o = &(struct outer) {&(struct pt) {a, a * 2}, a + 5};
  return o->p->x + o->p->y + o->z;
}

static int
nestedStatement1 (int a)
{
  return nestedStatement (a);
}

void
testNested (void)
{
  ASSERT (nested1 (2) == 13);
  ASSERT (nestedStatement1 (2) == 13);
}

/* One expression inlines two copies of the same function. */
static int
twoCopies (int a, int b)
{
  return sumPair (a) - sumPair (b);
}

/* Inline function calls two other inline functions. */
static inline int
wrapper (int a)
{
  return sumPair (a + 1) + scalar (a);
}

static int
wrapper1 (int a)
{
  return wrapper (a);
}

/* Loop body reinitializes the compound literal on each iteration. */
static inline int
loop (int a)
{
  int sum = 0;
  unsigned char i;

  for (i = 0; i < 3; i++)
    {
      int *p = &(int) {a + i};

      sum += *p;
    }
  return sum;
}

static int
loop1 (int a)
{
  return loop (a);
}

/* Caller passes a compound literal as the argument to an inlined call. */
static int
argument (int a)
{
  return sumPair ((int) {a + 2});
}

void
testCopies (void)
{
  ASSERT (twoCopies (20, 4) == 32);
  ASSERT (wrapper1 (6) == 22);
  ASSERT (loop1 (10) == 33);
  ASSERT (argument (1) == 7);
}

/* Later extern declaration requires an external definition. */
inline int
late (int a)
{
  struct pt *p = &(struct pt) {a, a + 1};

  return p->x + p->y;
}

extern int late (int a);
int (*volatile pLate) (int) = late;

void
testExternalDefinition (void)
{
  ASSERT (pLate (3) == 7);
  ASSERT (late (4) == 9);
}
