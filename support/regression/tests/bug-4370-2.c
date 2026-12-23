/* bug-4370-2.c
   Check sizeof and element values for conditional expressions combining
   pointers to arrays of known and unknown length on mcs51, including
   combinations of __xdata and generic pointers in both operand orders.
 */

#include <testfwk.h>

#ifdef __SDCC_mcs51
static volatile int c;
static __xdata int xa[3];
static int a[3];
#endif

void
testBug (void)
{
#ifdef __SDCC_mcs51
  __xdata int (*xcomplete)[3] = &xa;
  __xdata int (*xincomplete)[] = &xa;
  int (*complete)[3] = &a;
  int (*incomplete)[] = &a;

  ASSERT (sizeof *(c ? xcomplete : incomplete) == sizeof (int[3]));
  ASSERT (sizeof *(c ? incomplete : xcomplete) == sizeof (int[3]));
  ASSERT (sizeof *(c ? xincomplete : complete) == sizeof (int[3]));
  ASSERT (sizeof *(c ? complete : xincomplete) == sizeof (int[3]));
  ASSERT (sizeof *(c ? xcomplete : xincomplete) == sizeof (int[3]));
  ASSERT (sizeof *(c ? xincomplete : xcomplete) == sizeof (int[3]));

  xa[2] = 17;
  a[1] = 42;
  c = 0;
  ASSERT ((*(c ? xcomplete : incomplete))[1] == 42);
  ASSERT ((*(c ? incomplete : xcomplete))[2] == 17);
  ASSERT ((*(c ? xincomplete : complete))[1] == 42);
  c = 1;
  ASSERT ((*(c ? xcomplete : incomplete))[2] == 17);
  ASSERT ((*(c ? incomplete : xcomplete))[1] == 42);
  ASSERT ((*(c ? xincomplete : complete))[2] == 17);
#endif
}
