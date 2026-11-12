/* funptr-struct-return-xstack.c
   Indirect calls to functions returning a struct or union. Under
   --stack-auto --xstack on mcs51, local result objects reside on the
   external stack, where the caller also passes and removes the hidden
   return pointer.
 */
#include <testfwk.h>

#if !defined(__SDCC_hc08) && !defined(__SDCC_s08) && !defined(SDCC_MOS) // struct return not yet supported
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) // Lack of memory
struct s
{
  unsigned char a;
  int b;
  unsigned char c;
};

union u
{
  unsigned char a;
  long b;
};

struct s gs;

struct s
mk (void)
{
  struct s r;
  r.a = 0x12;
  r.b = 0x3456;
  r.c = 0x78;
  return r;
}

union u
mku (void)
{
  union u r;
  r.b = 0x12345678;
  return r;
}

/* Initialize a local struct from an indirect call. */
struct s
viaVariable (struct s (*fp) (void))
{
  struct s r = fp ();
  return r;
}

/* Return the result of an indirect call directly. */
struct s
viaReturn (struct s (*fp) (void))
{
  return fp ();
}

/* Assign to a local struct and read a parameter and local afterward. */
int
viaAssign (struct s (*fp) (void), int x, int y)
{
  struct s r;
  int z = x - y;

  r = fp ();
  return r.b + z + x;
}

/* Assign to a global struct rather than a stack variable. */
void
toStatic (struct s (*fp) (void))
{
  gs = fp ();
}

long
viaUnion (union u (*fp) (void))
{
  union u r;

  r = fp ();
  return r.b;
}

/* Loop enough calls to overflow a stack if the hidden pointer leaks. */
unsigned int
manyCalls (struct s (*fp) (void))
{
  unsigned char i;
  unsigned int sum = 0;

  for (i = 0; i < 100; i++)
    sum += fp ().a;
  return sum;
}
#endif
#endif

void
testFunPtrStructReturn (void)
{
#if !defined(__SDCC_hc08) && !defined(__SDCC_s08) && !defined(SDCC_MOS) // struct return not yet supported
#if !defined(__SDCC_pdk13) && !defined(__SDCC_pdk14) // Lack of memory
  struct s r;

  r = viaVariable (mk);
  ASSERT (r.a == 0x12);
  ASSERT (r.b == 0x3456);
  ASSERT (r.c == 0x78);

  r.b = 0;
  r = viaReturn (mk);
  ASSERT (r.a == 0x12);
  ASSERT (r.b == 0x3456);
  ASSERT (r.c == 0x78);

  ASSERT (viaAssign (mk, 0x100, 0x30) == 0x3456 + 0xd0 + 0x100);

  gs.b = 0;
  toStatic (mk);
  ASSERT (gs.a == 0x12);
  ASSERT (gs.b == 0x3456);
  ASSERT (gs.c == 0x78);

  ASSERT (viaUnion (mku) == 0x12345678);

  ASSERT (manyCalls (mk) == 100 * 0x12);
#endif
#endif
}
