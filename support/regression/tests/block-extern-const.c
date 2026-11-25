/* block-extern-const.c
   Const objects that a block declares with extern were read from the
   default data memory of the memory model. For ports that place const
   objects in code memory, such as mcs51, the value was the content of data
   memory at the address of the object.
 */

#include <testfwk.h>

#include <stdint.h>

struct pair
{
  uint8_t a;
  uint8_t b;
};

/* Defined before the functions that declare it in a block. */
const uint8_t early[4] = {0xa1, 0xa2, 0xa3, 0xa4};

/* Declared at file scope before the functions and defined after them. */
extern const uint8_t declared[4];

static uint8_t
constantIndex (void)
{
  extern const uint8_t table[4];

  return table[2];
}

static uint8_t
variableIndex (uint8_t i)
{
  extern const uint8_t table[4];

  return table[i];
}

static uint8_t
byteObject (void)
{
  extern const uint8_t single;

  return single;
}

static uint16_t
wordObject (void)
{
  extern const uint16_t wide;

  return wide;
}

static const uint8_t *
arrayAsPointer (void)
{
  extern const uint8_t table[4];

  return table;
}

static const uint8_t *
elementAddress (void)
{
  extern const uint8_t table[4];

  return &table[1];
}

static uint8_t
second (const uint8_t *p)
{
  return p[1];
}

static uint8_t
arrayAsArgument (void)
{
  extern const uint8_t table[4];

  return second (table);
}

static uint8_t
structMember (void)
{
  extern const struct pair record;

  return record.b;
}

static uint8_t
constPointers (void)
{
  extern const uint8_t *const names[2];

  return names[1][1];
}

static uint8_t
definedBefore (void)
{
  extern const uint8_t early[4];

  return early[1];
}

static uint8_t
declaredBefore (uint8_t i)
{
  extern const uint8_t declared[4];

  return declared[i];
}

static uint8_t
innerBlock (void)
{
  uint8_t table = 1;

  {
    extern const uint8_t table[4];

    return table[3];
  }
}

static uint8_t
declaredTwice (void)
{
  extern const uint8_t table[4];
  uint8_t sum;

  sum = table[0];
  extern const uint8_t table[4];
  sum += table[1];

  return sum;
}

/* Objects that are not const stay in data memory. */
static void
storeVariable (void)
{
  extern uint8_t variable;

  variable = 0x5a;
}

static void
storeCursor (void)
{
  extern const uint8_t table[4];
  extern const uint8_t *cursor;

  cursor = table + 3;
}

const uint8_t table[4] = {0x11, 0x22, 0x33, 0x44};
const uint8_t declared[4] = {0x51, 0x52, 0x53, 0x54};
const uint8_t single = 0x5b;
const uint16_t wide = 0x1234;
const struct pair record = {0x61, 0x62};
static const uint8_t name0[2] = {0x71, 0x72};
static const uint8_t name1[2] = {0x81, 0x82};
const uint8_t *const names[2] = {name0, name1};
uint8_t variable;
const uint8_t *cursor;

void
testConst (void)
{
  ASSERT (constantIndex () == 0x33);
  ASSERT (variableIndex (1) == 0x22);
  ASSERT (byteObject () == 0x5b);
  ASSERT (wordObject () == 0x1234);
  ASSERT (arrayAsPointer ()[3] == 0x44);
  ASSERT (*elementAddress () == 0x22);
  ASSERT (arrayAsArgument () == 0x22);
  ASSERT (structMember () == 0x62);
  ASSERT (constPointers () == 0x82);
  ASSERT (definedBefore () == 0xa2);
  ASSERT (declaredBefore (2) == 0x53);
  ASSERT (innerBlock () == 0x44);
  ASSERT (declaredTwice () == 0x33);
}

void
testNotConst (void)
{
  storeVariable ();
  ASSERT (variable == 0x5a);

  storeCursor ();
  ASSERT (*cursor == 0x44);
}
