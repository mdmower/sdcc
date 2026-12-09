/* bug-2987.c
   An array that is an element of an array or a member of a struct is the
   left operand of a subtraction. The result points to an element of that
   array, as the result of an addition does.
 */

#include <testfwk.h>

typedef char word_t[6];
typedef word_t line_t[3];

static const line_t text[2] = {
  { "0", "12", "345" },
  { "6789", "abcde", "f" }
};

static const line_t *const lines[] = { &text[0], &text[1] };

static int grid[2][3] = { {1, 2, 3}, {4, 5, 6} };

struct s
{
  int pad;
  int m[3];
  char n[2][3];
};

static struct s x = { 7, {8, 9, 10}, { {11, 12, 13}, {14, 15, 16} } };
static struct s *px = &x;

static volatile int v0 = 0;
static volatile int v1 = 1;
static volatile int v2 = 2;

/* the expressions of gcc-torture-execute-strlen-4.c */
void
testPointerToArray (void)
{
  int i1 = 1;

  ASSERT (**(*(lines[1]) - 1) == '3');
  ASSERT (**(*(lines[1]) - i1) == '3');
  ASSERT (**(*(lines[1]) - v1) == '3');
  ASSERT ((*(*(lines[1]) - v2))[1] == '2');
  ASSERT (*(*(*(lines[1]) + 2 - v1) + 3) == 'd');
}

void
testRow (void)
{
  int *p;

  ASSERT (*(grid[1] - 1) == 3);
  ASSERT (*(grid[1] - v1) == 3);
  ASSERT ((grid[1] - v2)[1] == 3);
  ASSERT (*(grid[1] + 3 - v1) == 6);
  ASSERT (*(grid[1] - v0) == 4);

  p = grid[1] - v0;
  ASSERT (p == &grid[1][0]);
  p = grid[1] + 3 - v2;
  ASSERT (p == &grid[1][1]);
  ASSERT (&grid[0][2] == grid[1] - v1);
  ASSERT ((grid[1] - v0) - grid[0] == 3);

  *(grid[0] + 3 - v1) = 30;
  ASSERT (grid[0][2] == 30);
}

static int
value (const int *p)
{
  return *p;
}

static int *
lastMember (void)
{
  return x.m + 3 - v1;
}

void
testMember (void)
{
  int *p;

  ASSERT (*(x.m - v0) == 8);
  ASSERT (*(x.m + 3 - v1) == 10);
  ASSERT ((x.m + 2 - v2)[1] == 9);
  ASSERT (*(px->m + 3 - v2) == 9);
  ASSERT (*(x.n[1] - v0) == 14);
  ASSERT (*(px->n[1] + 3 - v1) == 16);
  ASSERT (**(x.n + 2 - v1) == 14);

  p = x.m + 3 - v1;
  ASSERT (p == &x.m[2]);
  ASSERT (value (x.m + 3 - v2) == 9);
  ASSERT (lastMember () == &x.m[2]);

  *(x.m + 3 - v2) = 90;
  ASSERT (x.m[1] == 90);
}

void
testAuto (void)
{
  char rows[2][3];

  rows[0][2] = 21;
  rows[1][0] = 22;
  rows[1][2] = 23;

  ASSERT (*(rows[1] - 1) == 21);
  ASSERT (*(rows[1] - v1) == 21);
  ASSERT (*(rows[1] + 2 - v2) == 22);
  ASSERT ((*(rows + 2 - v1))[0] == 22);
  ASSERT ((rows[1] + 3 - v1)[0] == 23);
}
