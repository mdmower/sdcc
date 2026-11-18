/** assignment-volatile.c
    Verify that a volatile right operand of an assignment is evaluated
    only once even when the assignment's value is used.
 */

#include <testfwk.h>

#include <stdint.h>

/* Volatile objects read on the right-hand side. */
volatile uint8_t v8 = 200;
volatile uint16_t v16 = 50000u;
volatile uint32_t v32 = 0x89abcdeful;

/* Volatile objects written on the left-hand side. */
volatile uint8_t w8;
volatile uint16_t w16;
volatile uint32_t w32;

uint8_t g8;
uint16_t g16;
uint32_t g32;
uint8_t *p8 = &g8;

int16_t i;

static uint8_t
ret8 (void)
{
  return w8 = v8;
}

static uint16_t
arg16 (uint16_t a)
{
  return a + 1;
}

void
testValue (void)
{
  uint8_t c;
  uint16_t s;

  i = w8 = v8;
  ASSERT (i == 200);
  ASSERT (w8 == 200);

  g16 = w16 = v16;
  ASSERT (g16 == 50000u);
  ASSERT (w16 == 50000u);

  g32 = w32 = v32;
  ASSERT (g32 == 0x89abcdeful);
  ASSERT (w32 == 0x89abcdeful);

  g8 = 0;
  if ((c = v8) & 0x80)
    g8 = c;
  ASSERT (g8 == 200);

  g32 = s = v16;
  ASSERT (g32 == 50000ul);
  ASSERT (s == 50000u);

  g8 = 0;
  i = *p8 = v8;
  ASSERT (i == 200);
  ASSERT (g8 == 200);

  w8 = 0;
  ASSERT (ret8 () == 200);
  ASSERT (w8 == 200);

  ASSERT (arg16 (w16 = v16) == 50001u);
}

#ifdef __SDCC_stm8
/* On stm8, uCsim maps its simulator interface to 0x7fff. Sending the
   command 'I' with parameter 'p' queues the response bytes 2, 1, and 4,
   advancing by one byte per read of 0x7fff. Placing each volatile
   object so its last byte sits at 0x7fff lets the next read of sif
   reveal how many times an expression read that object. */
volatile __at (0x7fff) uint8_t sif;
volatile __at (0x7ffe) uint16_t sif16;
volatile __at (0x7ffc) uint32_t sif32;

uint8_t rest;

static void
sifStart (void)
{
  sif = 'I';
  sif = 'p';
}

/* Read the remaining response bytes and return the first of them, which
   is 1 when the preceding expression read sif once. Draining the final
   byte is required before the interface will accept another command. */
static uint8_t
sifNext (void)
{
  uint8_t next = sif;

  rest = sif;
  return next;
}

static uint8_t
sifRet (void)
{
  return w8 = sif;
}

static uint8_t
sifArg (uint8_t a)
{
  return a;
}
#endif

void
testReadOnce (void)
{
#ifdef __SDCC_stm8
  uint8_t c, next;
  uint16_t s;

  /* Skip the read-count checks if the uCsim interface does not answer '_' with '!'. */
  sif = '_';
  if (sif != '!')
    return;

  /* Chained assignment through a volatile left operand. */
  sifStart ();
  i = w8 = sif;
  next = sifNext ();
  ASSERT (i == 2);
  ASSERT (w8 == 2);
  ASSERT (next == 1);

  /* Assignment to a local variable used in a condition. */
  g8 = 0;
  sifStart ();
  if ((c = sif) & 2)
    g8 = c;
  next = sifNext ();
  ASSERT (g8 == 2);
  ASSERT (next == 1);

  /* Chained assignment through a dereferenced pointer. */
  g8 = 0;
  sifStart ();
  i = *p8 = sif;
  next = sifNext ();
  ASSERT (i == 2);
  ASSERT (g8 == 2);
  ASSERT (next == 1);

  /* Assignment value used as a return value and as a function argument. */
  sifStart ();
  c = sifRet ();
  next = sifNext ();
  ASSERT (c == 2);
  ASSERT (next == 1);

  sifStart ();
  c = sifArg (w8 = sif);
  next = sifNext ();
  ASSERT (c == 2);
  ASSERT (next == 1);

  /* 16-bit and 32-bit volatile right operands. */
  sifStart ();
  g32 = s = sif16;
  next = sifNext ();
  ASSERT ((uint8_t) g32 == 2);
  ASSERT (g32 == s);
  ASSERT (next == 1);

  sifStart ();
  g16 = w16 = sif16;
  next = sifNext ();
  ASSERT ((uint8_t) g16 == 2);
  ASSERT (g16 == w16);
  ASSERT (next == 1);

  sifStart ();
  g32 = w32 = sif32;
  next = sifNext ();
  ASSERT ((uint8_t) g32 == 2);
  ASSERT (g32 == w32);
  ASSERT (next == 1);

  /* Standalone assignment statement whose value is discarded. */
  sifStart ();
  w8 = sif;
  next = sifNext ();
  ASSERT (w8 == 2);
  ASSERT (next == 1);
#endif
}
