/* pointer-to-array-deref.c
   Tests applying '*' and '->' to dereferenced pointers to arrays and rows
   of multidimensional arrays. Such accesses must use the array's address
   directly instead of reading a pointer from the array's leading bytes.
 */

#include <testfwk.h>

#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) // Lack of memory
typedef char row_t[3];

struct t
{
  char a;
  char b;
};

struct u
{
  char c;
  char (*pm)[3];
};

static char rows[2][3] = { {11, 12, 13}, {21, 22, 23} };
static const char cube[2][2][2] = { { {1, 2}, {3, 4} }, { {5, 6}, {7, 8} } };
static struct t pairs[2][2] = { { {31, 32}, {33, 34} }, { {35, 36}, {37, 38} } };

static char (*p)[3] = rows;
static char (**pp)[3] = &p;
static char (*q)[2][3] = &rows;
static struct t (*pt)[2] = pairs;
static struct u x = { 0, rows };
static struct u *px = &x;

static volatile int v1 = 1;

static row_t *
row (int i)
{
  return rows + i;
}

static char
first (char (*r)[3])
{
  return **r;
}

static char
firstOf (char a[][3], int i)
{
  return **(a + i);
}

static void
setFirst (char (*r)[3], char c)
{
  **r = c;
}

static char
one (void)
{
  return 1;
}

static char
two (void)
{
  return 2;
}

static char (*fns[2][2]) (void) = { {one, two}, {two, one} };
static char (*(*pf)[2]) (void) = fns;
#endif

void
testPointer (void)
{
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) // Lack of memory
  ASSERT (**p == 11);
  ASSERT (**(p + 1) == 21);
  ASSERT (**(p + v1) == 21);
  ASSERT (**(p + 1 - v1) == 11);
  ASSERT (*(*p + 2) == 13);
  ASSERT ((*p)[1] == 12);

  ASSERT (***pp == 11);
  ASSERT (**(*pp + v1) == 21);
  ASSERT (***q == 11);
  ASSERT ((**q)[2] == 13);
  ASSERT (**(*q + v1) == 21);

  ASSERT (**x.pm == 11);
  ASSERT (**(x.pm + v1) == 21);
  ASSERT (**px->pm == 11);
  ASSERT (**(px->pm + v1) == 21);

  ASSERT (**row (v1) == 21);
  ASSERT (**(v1 ? p + 1 : p) == 21);
  ASSERT (first (p) == 11);
  ASSERT (first (rows + v1) == 21);
#endif
}

void
testArray (void)
{
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) // Lack of memory
  ASSERT (**rows == 11);
  ASSERT (**(rows + 1) == 21);
  ASSERT (**(rows + v1) == 21);
  ASSERT (**(rows + 1 - v1) == 11);
  ASSERT (*(*(rows + v1) + 2) == 23);
  ASSERT (*rows[v1] == 21);

  ASSERT (***cube == 1);
  ASSERT (***(cube + v1) == 5);
  ASSERT (**(*cube + v1) == 3);
  ASSERT (**(*(cube + v1) + v1) == 7);
  ASSERT (**cube[v1] == 5);
  ASSERT ((**(cube + v1))[1] == 6);

  ASSERT (firstOf (rows, 0) == 11);
  ASSERT (firstOf (rows, v1) == 21);
#endif
}

void
testWrite (void)
{
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) // Lack of memory
  char loc[2][3];
  char (*lp)[3] = loc;

  **loc = 41;
  **(loc + v1) = 51;
  ASSERT (loc[0][0] == 41);
  ASSERT (loc[1][0] == 51);
  ASSERT (**lp == 41);
  ASSERT (**(lp + v1) == 51);

  **lp = 42;
  **(lp + v1) = 52;
  ASSERT (loc[0][0] == 42);
  ASSERT (loc[1][0] == 52);
  ASSERT (**loc == 42);
  ASSERT (**(loc + v1) == 52);

  **lp += 2;
  ASSERT (loc[0][0] == 44);
  ASSERT ((**(lp + v1))++ == 52);
  ASSERT (loc[1][0] == 53);
  ASSERT (++**loc == 45);
  ASSERT (loc[0][0] == 45);

  setFirst (loc + v1, 61);
  ASSERT (loc[1][0] == 61);

  ASSERT (**lp++ == 45);
  ASSERT (**lp == 61);
  ASSERT (**--lp == 45);

  **(p + v1) = 71;
  ASSERT (rows[1][0] == 71);
  ***pp = 72;
  ASSERT (rows[0][0] == 72);
  **(rows + v1) = 21;
  **rows = 11;
  ASSERT (rows[1][0] == 21);
  ASSERT (rows[0][0] == 11);
#endif
}

void
testStruct (void)
{
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) // Lack of memory
  ASSERT ((*pt)->b == 32);
  ASSERT ((*(pt + v1))->b == 36);
  ASSERT ((**pt).a == 31);
  ASSERT ((*(*pt + v1)).a == 33);

  ASSERT ((*pairs)->b == 32);
  ASSERT ((*(pairs + v1))->b == 36);
  ASSERT ((**(pairs + v1)).a == 35);
  ASSERT (pairs[v1]->a == 35);

  (*(pt + v1))->b = 46;
  ASSERT (pairs[1][0].b == 46);
  (*pairs)->a = 41;
  ASSERT (pairs[0][0].a == 41);
#endif
}

void
testFunctionPointer (void)
{
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) // Lack of memory
  ASSERT ((**fns) () == 1);
  ASSERT ((**(fns + v1)) () == 2);
  ASSERT ((**pf) () == 1);
  ASSERT ((**(pf + v1)) () == 2);
  ASSERT ((*(*pf)[v1]) () == 2);
#endif
}
