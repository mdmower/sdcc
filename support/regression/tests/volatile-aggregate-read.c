/** volatile-aggregate-read.c
    Verify that a read of a volatile struct or union member or a volatile
    array element occurs once at the assignment, so later changes to the
    object do not alter the captured value.
 */

#include <testfwk.h>

struct s
{
  unsigned char c;
  volatile unsigned char m;
  volatile unsigned int w;
};

struct in
{
  unsigned char c;
  unsigned char d;
};

struct out
{
  unsigned char c;
  volatile struct in in;
};

union u
{
  unsigned char b[2];
  volatile unsigned char m;
};

__data struct s st;
__data volatile unsigned char a[4];
__data volatile struct in vst;
__data struct out o;
__data union u un;

#ifdef __SDCC_mcs51
/* Modify each object via inline assembly on mcs51 to simulate an
   external update from an interrupt handler or hardware device. A
   normal C assignment to the same object prevents pseudo-symbol
   conversion and would bypass the optimization under test. */
#define CHANGE_ST_M()   __asm__ ("mov (_st + 1),#0x22")
#define CHANGE_ST_W()   __asm__ ("mov (_st + 2),#0x22\nmov (_st + 3),#0x22")
#define CHANGE_A_1()    __asm__ ("mov (_a + 1),#0x22")
#define CHANGE_VST_C()  __asm__ ("mov _vst,#0x22")
#define CHANGE_O_IN_D() __asm__ ("mov (_o + 2),#0x22")
#define CHANGE_UN_M()   __asm__ ("mov _un,#0x22")
#else
#define CHANGE_ST_M()   (st.m = 0x22)
#define CHANGE_ST_W()   (st.w = 0x2222)
#define CHANGE_A_1()    (a[1] = 0x22)
#define CHANGE_VST_C()  (vst.c = 0x22)
#define CHANGE_O_IN_D() (o.in.d = 0x22)
#define CHANGE_UN_M()   (un.m = 0x22)
#endif

unsigned char g, h;
unsigned int gi, hi;

/* Each helper uses a read value twice and updates the object in between. */
static void
member (void)
{
  unsigned char x = st.m;

  g = x;
  CHANGE_ST_M ();
  h = x;
}

static void
member16 (void)
{
  unsigned int x = st.w;

  gi = x;
  CHANGE_ST_W ();
  hi = x;
}

static void
element (void)
{
  unsigned char x = a[1];

  g = x;
  CHANGE_A_1 ();
  h = x;
}

static void
memberOfVolatile (void)
{
  unsigned char x = vst.c;

  g = x;
  CHANGE_VST_C ();
  h = x;
}

static void
memberOfMember (void)
{
  unsigned char x = o.in.d;

  g = x;
  CHANGE_O_IN_D ();
  h = x;
}

static void
memberOfUnion (void)
{
  unsigned char x = un.m;

  g = x;
  CHANGE_UN_M ();
  h = x;
}

/* Each helper uses a read value once, after updating the object. */
static void
memberLater (void)
{
  unsigned char x = st.m;

  CHANGE_ST_M ();
  g = x + 1;
}

static void
member16Later (void)
{
  unsigned int x = st.w;

  CHANGE_ST_W ();
  gi = x + 1;
}

void
testUsedTwice (void)
{
  st.m = 0x11;
  member ();
  ASSERT (g == 0x11);
  ASSERT (h == 0x11);
  ASSERT (st.m == 0x22);

  st.w = 0x1111;
  member16 ();
  ASSERT (gi == 0x1111);
  ASSERT (hi == 0x1111);
  ASSERT (st.w == 0x2222);

  a[1] = 0x11;
  element ();
  ASSERT (g == 0x11);
  ASSERT (h == 0x11);
  ASSERT (a[1] == 0x22);

  vst.c = 0x11;
  memberOfVolatile ();
  ASSERT (g == 0x11);
  ASSERT (h == 0x11);
  ASSERT (vst.c == 0x22);

  o.in.d = 0x11;
  memberOfMember ();
  ASSERT (g == 0x11);
  ASSERT (h == 0x11);
  ASSERT (o.in.d == 0x22);

  un.m = 0x11;
  memberOfUnion ();
  ASSERT (g == 0x11);
  ASSERT (h == 0x11);
  ASSERT (un.m == 0x22);
}

void
testUsedLater (void)
{
  st.m = 0x11;
  memberLater ();
  ASSERT (g == 0x12);
  ASSERT (st.m == 0x22);

  st.w = 0x1111;
  member16Later ();
  ASSERT (gi == 0x1112);
  ASSERT (st.w == 0x2222);
}
