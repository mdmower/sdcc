/* bug-4240.c
   Verify that loop reversal preserves iteration order when a loop body
   uses the loop control variable through a cast or directly as an if
   condition.
 */

#include <testfwk.h>

#include <stdint.h>

static uint8_t seq, k, n, m;

static uint8_t
get (void)
{
  return seq++;
}

static uint8_t
withCall (void)
{
  static uint8_t i;
  uint8_t bad = 0;

  for (i = 0; i < 15; i++)
    if (get () != (uint8_t)i)
      bad++;
  return bad;
}

static void
withCast (void)
{
  static uint8_t i;

  for (i = 0; i < 15; i++)
    if ((uint8_t)i == k)
      k++;
}

static void
asCondition (void)
{
  uint8_t i;

  for (i = 0; i < 10; i++)
    if (i)
      n++;
}

static void
castToWider (void)
{
  uint8_t i;

  for (i = 0; i < 10; i++)
    if ((unsigned int)i == m)
      m += 2;
}

void
testBug (void)
{
  seq = 0;
  k = 0;
  n = 0;
  m = 0;

  ASSERT (withCall () == 0);

  withCast ();
  ASSERT (k == 15);

  asCondition ();
  ASSERT (n == 9);

  castToWider ();
  ASSERT (m == 10);
}
