/** designated-alternative.c
    Test zero-initialization of omitted members when a designator names a
    member of a later alternative of an anonymous union in objects
    initialized by generated code (C11 6.7.9p19 and p21).

    Each helper with an automatic object runs twice and fills the object
    with a nonzero pattern before returning, so the second call catches
    any byte that the initialization fails to write.
 */

#include <testfwk.h>
#include <string.h>

/* Both lo and hi lie within the bytes of raw. */
struct pair
{
  unsigned char p;
  union
  {
    unsigned int raw;
    struct
    {
      unsigned char lo, hi;
    };
  };
  unsigned char q;
};

/* On targets with a 2-byte int, a and b overlap i, while c lies past i. */
struct triple
{
  unsigned char p;
  union
  {
    unsigned int i;
    struct
    {
      unsigned char a, b, c;
    };
  };
  unsigned char q;
};

/* The anonymous union has three alternatives of 1, 2, and 3 bytes. */
struct three
{
  unsigned char n;
  union
  {
    unsigned char a;
    struct
    {
      unsigned char b, c;
    };
    struct
    {
      unsigned char d, e, f;
    };
  };
  unsigned char z;
};

/* On 8-bit targets with a 2-byte int, w in the second alternative
   overlaps hi and m in the third, with x immediately following. */
struct wide
{
  unsigned char n;
  union
  {
    unsigned char r;
    struct
    {
      unsigned char b0;
      unsigned int w;
      unsigned char x;
    };
    struct
    {
      unsigned char lo, hi, m;
    };
  };
  unsigned char z;
};

/* The first union alternative contains a nested anonymous union. */
union outer
{
  struct
  {
    unsigned char p;
    union
    {
      unsigned char x;
      unsigned char y;
    };
    unsigned char z;
  };
  unsigned char l[3];
};

/* The second union alternative contains a nested anonymous union. */
union second
{
  unsigned char l[3];
  struct
  {
    unsigned char p;
    union
    {
      unsigned char x;
      unsigned char y;
    };
    unsigned char z;
  };
};

/* The first union alternative ends with a nested anonymous union. */
union ends
{
  struct
  {
    unsigned char a;
    union
    {
      unsigned char b;
      unsigned char c;
    };
  };
  struct
  {
    unsigned char d, e;
  };
};

/* Generated code initializes gouter in the mcs51 small and medium models. */
union outer gouter = {.y = 2, 3};

static void
pairHi (void)
{
  struct pair v = {.hi = 0x12};

  ASSERT (v.p == 0);
  ASSERT (v.lo == 0);
  ASSERT (v.hi == 0x12);
  ASSERT (v.q == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
pairPlainHi (void)
{
  struct pair v = {1, .hi = 0x12};

  ASSERT (v.p == 1);
  ASSERT (v.lo == 0);
  ASSERT (v.hi == 0x12);
  ASSERT (v.q == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
pairPlainLo (void)
{
  struct pair v = {1, .lo = 0x34};

  ASSERT (v.p == 1);
  ASSERT (v.lo == 0x34);
  ASSERT (v.hi == 0);
  ASSERT (v.q == 0);
  memset (&v, 0xa5, sizeof (v));
}

void
testPair (void)
{
  pairHi ();
  pairHi ();
  pairPlainHi ();
  pairPlainHi ();
  pairPlainLo ();
  pairPlainLo ();
}

static void
tripleFirst (void)
{
  struct triple v = {1, .a = 2, .q = 5};

  ASSERT (v.p == 1);
  ASSERT (v.a == 2);
  ASSERT (v.b == 0);
  ASSERT (v.c == 0);
  ASSERT (v.q == 5);
  memset (&v, 0xa5, sizeof (v));
}

static void
tripleMiddle (void)
{
  struct triple v = {1, .b = 3};

  ASSERT (v.p == 1);
  ASSERT (v.a == 0);
  ASSERT (v.b == 3);
  ASSERT (v.c == 0);
  ASSERT (v.q == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
tripleLast (void)
{
  struct triple v = {.c = 4};

  ASSERT (v.p == 0);
  ASSERT (v.a == 0);
  ASSERT (v.b == 0);
  ASSERT (v.c == 4);
  ASSERT (v.q == 0);
  memset (&v, 0xa5, sizeof (v));
}

void
testTriple (void)
{
  tripleFirst ();
  tripleFirst ();
  tripleMiddle ();
  tripleMiddle ();
  tripleLast ();
  tripleLast ();
}

static void
threeSecond (void)
{
  struct three v = {100, .c = 3, 9};

  ASSERT (v.n == 100);
  ASSERT (v.b == 0);
  ASSERT (v.c == 3);
  ASSERT (v.z == 9);
  memset (&v, 0xa5, sizeof (v));
}

static void
threeThird (void)
{
  struct three v = {.d = 1, .f = 3};

  ASSERT (v.n == 0);
  ASSERT (v.d == 1);
  ASSERT (v.e == 0);
  ASSERT (v.f == 3);
  ASSERT (v.z == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
wideThird (void)
{
  struct wide v = {9, .lo = 4, .hi = 7};

  ASSERT (v.n == 9);
  ASSERT (v.lo == 4);
  ASSERT (v.hi == 7);
  ASSERT (v.m == 0);
  ASSERT (v.z == 0);
  memset (&v, 0xa5, sizeof (v));
}

void
testThree (void)
{
  threeSecond ();
  threeSecond ();
  threeThird ();
  threeThird ();
  wideThird ();
  wideThird ();
}

static void
outerInner (void)
{
  union outer v = {.y = 2};

  ASSERT (v.p == 0);
  ASSERT (v.y == 2);
  ASSERT (v.z == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
secondInner (void)
{
  union second v = {.y = 2};

  ASSERT (v.p == 0);
  ASSERT (v.y == 2);
  ASSERT (v.z == 0);
  memset (&v, 0xa5, sizeof (v));
}

static void
endsInner (void)
{
  union ends v = {.c = 9};

  ASSERT (v.a == 0);
  ASSERT (v.c == 9);
  memset (&v, 0xa5, sizeof (v));
}

static void
endsLater (void)
{
  union ends v = {.e = 5};

  ASSERT (v.d == 0);
  ASSERT (v.e == 5);
  memset (&v, 0xa5, sizeof (v));
}

void
testUnion (void)
{
  outerInner ();
  outerInner ();
  secondInner ();
  secondInner ();
  endsInner ();
  endsInner ();
  endsLater ();
  endsLater ();

  ASSERT (gouter.p == 0);
  ASSERT (gouter.y == 2);
  ASSERT (gouter.z == 3);
}
