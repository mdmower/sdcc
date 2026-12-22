/* bug-4356.c
   Initializer lists that leave out the braces of a nested struct, union,
   or array. The initializers of such a list are for the members or
   elements of the nested object in their order, and the list continues
   with the member or element behind the nested object (C11 6.7.9p20). The
   list {0} for a struct whose first member is a struct is one of them.

   Behind a designator for a member of a nested struct, the list continues
   with the next member of that struct. An array without a length gets as
   many elements as the list initializes, which can be fewer than the list
   has entries.
 */

#include <testfwk.h>

struct T { struct { int i; } h; };
struct A { char a[2]; char z; };
struct pair { char x; char y; };
struct record { struct pair pair; char name[3]; char tail; };
union U { struct pair p; int i; };
struct W { union U u; char z; };
struct B { struct { unsigned char lo : 3; unsigned char hi : 5; } f; char c; };
struct O { struct record r; char t; };
struct N { struct pair p; char z; };
struct node { const struct node *next; char v; };

static char forty = 40;

static struct T st = {42};
static struct N sn = {.p.x = 4, 5};
static const struct A sa[2] = {40, 1, 2, 3};
static const char sm[][2] = {1, 2, 3, 4, 5};
static const struct record sr = {.pair.x = 4, 5, {"hi"}, 6};
static const struct W sw = {1, 2, 3};
static const struct B sb = {5, 17, 9};
static const struct O so = {1, 2, "ab", 3, 4};
static const struct node sl[] = {&sl[1], 1, 0, 2};

static int
literal (int i)
{
  return ((struct T){i}).h.i;
}

void
testStatic (void)
{
  ASSERT (st.h.i == 42);
  ASSERT (sn.p.x == 4 && sn.p.y == 5 && sn.z == 0);
  ASSERT (sa[0].a[0] == 40 && sa[0].a[1] == 1 && sa[0].z == 2);
  ASSERT (sa[1].a[0] == 3 && sa[1].a[1] == 0 && sa[1].z == 0);
  ASSERT (sizeof (sm) == 6);
  ASSERT (sm[0][1] == 2 && sm[1][0] == 3 && sm[2][0] == 5 && sm[2][1] == 0);
  ASSERT (sr.pair.x == 4 && sr.pair.y == 5 && sr.tail == 6);
  ASSERT (sr.name[0] == 'h' && sr.name[1] == 'i' && sr.name[2] == 0);
  ASSERT (sw.u.p.x == 1 && sw.u.p.y == 2 && sw.z == 3);
  ASSERT (sb.f.lo == 5 && sb.f.hi == 17 && sb.c == 9);
  ASSERT (so.r.pair.x == 1 && so.r.pair.y == 2 && so.r.tail == 3 && so.t == 4);
  ASSERT (so.r.name[0] == 'a' && so.r.name[1] == 'b' && so.r.name[2] == 0);
  ASSERT (sizeof (sl) == 2 * sizeof (struct node));
  ASSERT (sl[0].next == &sl[1] && sl[0].v == 1 && sl[1].next == 0 && sl[1].v == 2);
}

void
testAuto (void)
{
  char v = forty;
  struct T t = {42};
  struct A a[2] = {v, 1, 2, 3};
  static struct A s = {40, 1, 2};

  ASSERT (literal (42) == 42);
  ASSERT (t.h.i == 42);
  ASSERT (a[0].a[0] == 40 && a[0].a[1] == 1 && a[0].z == 2);
  ASSERT (a[1].a[0] == 3 && a[1].a[1] == 0 && a[1].z == 0);
  ASSERT (s.a[0] == 40 && s.a[1] == 1 && s.z == 2);
}

void
testArray (void)
{
  char v = forty;
  char m[][2] = {v, 2, 3};
  char q[2][2][2] = {{1}, {2, 3, 4}};
  struct { char a[2]; char b; } w[] = {{1}, 2};

  ASSERT (sizeof (m) == 4);
  ASSERT (m[0][0] == 40 && m[0][1] == 2 && m[1][0] == 3 && m[1][1] == 0);
  ASSERT (q[0][0][0] == 1 && q[0][0][1] == 0 && q[0][1][0] == 0 && q[0][1][1] == 0);
  ASSERT (q[1][0][0] == 2 && q[1][0][1] == 3 && q[1][1][0] == 4 && q[1][1][1] == 0);
  ASSERT (sizeof (w) == 6);
  ASSERT (w[0].a[0] == 1 && w[0].a[1] == 0 && w[0].b == 0);
  ASSERT (w[1].a[0] == 2 && w[1].a[1] == 0 && w[1].b == 0);
  ASSERT (sizeof ((char[][2]){1, 2, 3}) == 4);
  ASSERT (((char[][2]){v, 2, 3})[1][0] == 3);
}

void
testDesignator (void)
{
  char v = forty;
  struct record r = {.pair.x = v, 5, {"hi"}, 6};
  struct N n = {.p.x = v, 5};
  char d[2][2] = {[1][0] = 3, 4};
  struct W w = {.u = 1, 2, .z = 3};

  ASSERT (r.pair.x == 40 && r.pair.y == 5 && r.tail == 6);
  ASSERT (r.name[0] == 'h' && r.name[1] == 'i' && r.name[2] == 0);
  ASSERT (n.p.x == 40 && n.p.y == 5 && n.z == 0);
  ASSERT (d[0][0] == 0 && d[0][1] == 0 && d[1][0] == 3 && d[1][1] == 4);
  ASSERT (w.u.p.x == 1 && w.u.p.y == 2 && w.z == 3);
}

void
testUnion (void)
{
  char v = forty;
  union U u = {1, 2};
  struct W w = {v, 2, 3};
  struct B b = {5, 17, 9};

  ASSERT (u.p.x == 1 && u.p.y == 2);
  ASSERT (w.u.p.x == 40 && w.u.p.y == 2 && w.z == 3);
  ASSERT (b.f.lo == 5 && b.f.hi == 17 && b.c == 9);
}

void
testZero (void)
{
  struct N n = {0};
  char z[2][2] = {5};

  ASSERT (n.p.x == 0 && n.p.y == 0 && n.z == 0);
  ASSERT (z[0][0] == 5 && z[0][1] == 0 && z[1][0] == 0 && z[1][1] == 0);
}

/* With --xstack, mcs51 functions that return a struct store it through a
   wrong pointer. */
#ifndef __SDCC_USE_XSTACK
static struct pair
makePair (void)
{
  struct pair p = {7, 8};

  return p;
}
#endif

void
testWhole (void)
{
  struct pair p = {1, 2};
  struct O o = {p, "ab", 3, 4};
#ifndef __SDCC_USE_XSTACK
  struct pair makePair (void), c[] = {makePair ()}, d = {3, 4};
#endif

  ASSERT (o.r.pair.x == 1 && o.r.pair.y == 2 && o.r.tail == 3 && o.t == 4);
  ASSERT (o.r.name[0] == 'a' && o.r.name[1] == 'b' && o.r.name[2] == 0);
#ifndef __SDCC_USE_XSTACK
  ASSERT (sizeof (c) == 2);
  ASSERT (c[0].x == 7 && c[0].y == 8 && d.x == 3 && d.y == 4);
#endif
}
