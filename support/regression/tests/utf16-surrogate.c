/* utf16-surrogate.c
   Test surrogate pair encoding in UTF-16 string literals.
 */

#include <testfwk.h>

#if defined(__SDCC) || defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L && !defined(__APPLE__) && !defined(__OpenBSD__) // macOS and OpenBSD do not provide uchar.h
#include <uchar.h> // Defines char16_t
#define HAVE_UCHAR
#endif

#define ELEMENTS(a) (sizeof (a) / sizeof ((a)[0]))

#ifdef HAVE_UCHAR
/* Cover the supplementary-plane bounds and values straddling U+100000. */
static const char16_t s16[] = u"\U00010000\U000fffff\U00100000\U0010ffff";
static const char16_t e16[] = {0xd800, 0xdc00, 0xdbbf, 0xdfff, 0xdbc0, 0xdc00, 0xdbff, 0xdfff, 0};

/* Mix single-unit BMP characters with surrogate pairs from both universal
   character names and literal source characters. */
static const char16_t m16[] = u"A\U0001f600€😀\U00010437z";
static const char16_t em16[] = {'A', 0xd83d, 0xde00, 0x20ac, 0xd83d, 0xde00, 0xd801, 0xdc37, 'z', 0};
#endif

void
testPairs (void)
{
#ifdef HAVE_UCHAR
  unsigned char i;

  ASSERT (ELEMENTS (s16) == ELEMENTS (e16));
  for (i = 0; i < ELEMENTS (e16); i++)
    ASSERT (s16[i] == e16[i]);
#endif
}

void
testMixed (void)
{
#ifdef HAVE_UCHAR
  unsigned char i;

  ASSERT (ELEMENTS (m16) == ELEMENTS (em16));
  for (i = 0; i < ELEMENTS (em16); i++)
    ASSERT (m16[i] == em16[i]);
#endif
}

/* Test a local array with adjacent literals and a pointer to a literal. */
void
testLocal (void)
{
#ifdef HAVE_UCHAR
  char16_t a16[] = u"\U0001f600" u"A" "\U00100000";
  const char16_t *p16 = u"\U0010fffe";

  ASSERT (ELEMENTS (a16) == 6);
  ASSERT (a16[0] == 0xd83d);
  ASSERT (a16[1] == 0xde00);
  ASSERT (a16[2] == 'A');
  ASSERT (a16[3] == 0xdbc0);
  ASSERT (a16[4] == 0xdc00);
  ASSERT (a16[5] == 0);

  ASSERT (p16[0] == 0xdbff);
  ASSERT (p16[1] == 0xdffe);
  ASSERT (p16[2] == 0);
#endif
}
