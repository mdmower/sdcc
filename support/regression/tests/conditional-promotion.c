/* conditional-promotion.c
   The integer promotions of the second and third operands of the
   conditional operator. C promotes operands of char size and bool
   operands to int, so the result is an int, and it is not unsigned.
 */

#include <testfwk.h>

#define IS_INT(e) _Generic ((e), int : 1, default : 0)

volatile unsigned char c1 = 1;
volatile unsigned char c0 = 0;
volatile unsigned char u240 = 240;
volatile signed char sm3 = -3;
volatile int vm1 = -1;
volatile _Bool b1 = 1;

/* A signed char constant from 0 to 127 as the second operand and an
   unsigned char object as the third operand */
void
testConstSecond (void)
{
  int i;
  long l;
  unsigned char d;

  ASSERT ((c1 ? (signed char)5 : u240) > -1);
  ASSERT ((c0 ? (signed char)5 : u240) > -1);
  ASSERT ((c1 ? (signed char)5 : u240) > vm1);
  ASSERT ((c0 ? (signed char)5 : u240) - 241 < 0);
  ASSERT ((c1 ? (signed char)0 : u240) - 1 < 0);
  ASSERT ((c1 ? (signed char)127 : u240) / -1 == -127);
  ASSERT ((c0 ? (signed char)127 : u240) / vm1 == -240);

  /* the result as a long */
  l = (c1 ? (signed char)5 : u240) - 10;
  ASSERT (l == -5);
  l = -(c0 ? (signed char)5 : u240);
  ASSERT (l == -240);
  l = (c0 ? (signed char)5 : u240) * vm1;
  ASSERT (l == -240);

  ASSERT (IS_INT (c1 ? (signed char)5 : u240));
  ASSERT (IS_INT (c1 ? (signed char)127 : u240));

  /* the value alone */
  i = c1 ? (signed char)5 : u240;
  ASSERT (i == 5);
  i = c0 ? (signed char)5 : u240;
  ASSERT (i == 240);
  d = c0 ? (signed char)5 : u240;
  ASSERT (d == 240);

  /* a bool object as the third operand */
  ASSERT ((c1 ? (signed char)5 : b1) > -1);
  ASSERT ((c0 ? (signed char)5 : b1) - 2 < 0);

  /* a constant as the first operand */
  ASSERT ((1 ? (signed char)5 : u240) > -1);
  ASSERT ((0 ? (signed char)5 : u240) - 241 < 0);
  ASSERT ((0 ? (signed char)5 : u240) / vm1 == -240);
}

/* A signed char constant from 0 to 127 as the second operand and an
   unsigned char constant as the third operand */
void
testTwoConst (void)
{
  long l;

  ASSERT ((c1 ? (signed char)5 : (unsigned char)240) > -1);
  ASSERT ((c0 ? (signed char)5 : (unsigned char)240) > -1);
  ASSERT ((c0 ? (signed char)5 : (unsigned char)240) - 241 < 0);
  ASSERT ((c1 ? (signed char)5 : (30 * 8)) > vm1);
  ASSERT ((c0 ? (signed char)127 : (30 * 8)) / vm1 == -240);
  l = -(c0 ? (signed char)5 : (unsigned char)240);
  ASSERT (l == -240);
  ASSERT (IS_INT (c1 ? (signed char)5 : (unsigned char)240));

  /* an unsigned char holds both constants */
  ASSERT ((c1 ? (signed char)5 : (unsigned char)100) > -1);
  ASSERT ((c0 ? (signed char)5 : (unsigned char)100) - 101 < 0);
  ASSERT ((c0 ? (signed char)5 : (10 * 10)) / vm1 == -100);
}

/* A bool constant as the second operand. The C23 keywords true and false
   are such constants. */
void
testBoolConst (void)
{
  long l;

  ASSERT ((c1 ? (_Bool)1 : u240) > -1);
  ASSERT ((c0 ? (_Bool)1 : u240) > vm1);
  ASSERT ((c0 ? (_Bool)0 : u240) - 241 < 0);
  ASSERT ((c1 ? (_Bool)0 : u240) - 1 < 0);
  ASSERT ((c0 ? (_Bool)1 : u240) / vm1 == -240);
  l = -(c1 ? (_Bool)1 : u240);
  ASSERT (l == -1);
  ASSERT ((c1 ? (_Bool)1 : (unsigned char)240) > -1);
  ASSERT ((c0 ? (_Bool)0 : (30 * 8)) - 241 < 0);
  ASSERT (IS_INT (c1 ? (_Bool)1 : u240));

  /* the operands in the other order */
  ASSERT ((c0 ? u240 : (_Bool)1) > -1);
  ASSERT ((c1 ? u240 : (_Bool)0) - 241 < 0);
  ASSERT ((c0 ? u240 : (_Bool)1) - 2 < 0);
}

/* The operands in the other order, and constants of other kinds */
void
testOrder (void)
{
  long l;

  ASSERT ((c1 ? u240 : (signed char)5) > -1);
  ASSERT ((c0 ? u240 : (signed char)5) > vm1);
  ASSERT ((c1 ? u240 : (signed char)5) - 241 < 0);
  ASSERT ((c1 ? (unsigned char)240 : (signed char)5) > -1);
  ASSERT ((c1 ? (unsigned char)240 : (signed char)5) - 241 < 0);
  l = -(c1 ? u240 : (signed char)5);
  ASSERT (l == -240);

  ASSERT ((c1 ? 5 : u240) > -1);
  ASSERT ((c0 ? 5 : u240) - 241 < 0);
  ASSERT ((c1 ? (2 + 3) : u240) > -1);
  ASSERT ((c0 ? (2 + 3) : u240) - 241 < 0);
  ASSERT ((c1 ? 'a' : u240) > -1);
  ASSERT ((c0 ? (unsigned char)5 : u240) / vm1 == -240);
}

/* Operands that can be negative */
void
testNegative (void)
{
  ASSERT ((c1 ? (signed char)-5 : u240) == -5);
  ASSERT ((c0 ? (signed char)-5 : u240) == 240);
  ASSERT ((c1 ? (signed char)-5 : (unsigned char)240) == -5);
  ASSERT ((c0 ? (signed char)-5 : (unsigned char)240) == 240);
  ASSERT ((c1 ? (signed char)-5 : (unsigned char)100) == -5);
  ASSERT ((c0 ? u240 : (signed char)-5) == -5);
  ASSERT ((c1 ? u240 : (signed char)-5) == 240);

  ASSERT ((c1 ? sm3 : u240) == -3);
  ASSERT ((c0 ? sm3 : u240) == 240);
  ASSERT ((c1 ? u240 : sm3) == 240);
  ASSERT ((c0 ? u240 : sm3) == -3);
  ASSERT ((c1 ? sm3 : (unsigned char)240) == -3);
  ASSERT ((c0 ? sm3 : (unsigned char)240) == 240);
  ASSERT ((c1 ? sm3 : (unsigned char)100) == -3);
  ASSERT ((c0 ? sm3 : (unsigned char)100) == 100);
  ASSERT ((c1 ? (unsigned char)240 : sm3) == 240);
  ASSERT ((c0 ? (unsigned char)240 : sm3) == -3);
  ASSERT ((c1 ? (unsigned char)100 : sm3) == 100);
  ASSERT ((c0 ? (unsigned char)100 : sm3) == -3);
  ASSERT ((c1 ? (signed char)5 : sm3) == 5);
  ASSERT ((c0 ? (signed char)5 : sm3) == -3);
}
