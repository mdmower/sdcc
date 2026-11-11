/* bug-2691.c
   Test taking the address of an element of an array of object pointers
   that is nested in another array or a struct. The resulting address
   must have a pointer-to-element type so that pointer arithmetic,
   subscripting, subtraction, and conversions to void * work properly
   and do not trigger "need pointerCode" or a wrong generic-pointer
   address space on mcs51.
 */

#include <testfwk.h>

#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) // Lack of memory
struct s
{
  char c;
  char *names[2];
  void *ptrs[2];
};

long g;
char buf[2];
long *arr[2][2];
void *varr[2][2];
void *q;
struct s st;
unsigned char one = 1;

/* Reduced Csmith loop storing through &l_15[1][0]. */
static unsigned char
fromReport (void)
{
  long *l_2 = &g;
  unsigned char n = 0;

  for (g = 0; g > -3; g -= 1)
    {
      long **l_15[2][2] = {{&l_2, 0}, {&l_2, 0}};
      long ***l_14 = &l_15[1][0];

      (*l_14) = 0;
      if (l_15[1][0] == 0 && l_15[0][0] == &l_2)
        n++;
    }
  return n;
}

static void
store (void *p, void *v)
{
  *(void **)p = v;
}

/* Convert element addresses to void * by assignment and in calls. */
static void
toVoid (void)
{
  q = &varr[1][1];
  *(void **)q = &g;
  store (&varr[0][1], buf);
  store (&st.ptrs[one], buf + 1);
}

static void
arith (void)
{
  long **p = &arr[1][0] + 1;
  char **n = &st.names[0] + one;

  *p = &g;
  *n = buf;
  (&arr[0][0])[1] = &g;
}
#endif

void
testBug (void)
{
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) // Lack of memory
  ASSERT (fromReport () == 3);

  toVoid ();
  ASSERT (varr[1][1] == &g);
  ASSERT (varr[0][1] == buf);
  ASSERT (varr[0][0] == 0 && varr[1][0] == 0);
  ASSERT (st.ptrs[1] == buf + 1);
  ASSERT (st.ptrs[0] == 0);

  arith ();
  ASSERT (arr[1][1] == &g);
  ASSERT (st.names[1] == buf);
  ASSERT (arr[0][1] == &g);
  ASSERT (arr[0][0] == 0 && arr[1][0] == 0 && st.names[0] == 0 && st.c == 0);

  ASSERT (&arr[one][1] - &arr[0][one] == 2);
  ASSERT (*(&arr[one][0])[one] == g);
#endif
}
