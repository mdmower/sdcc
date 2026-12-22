/* bug-4356.c

   Diagnostic checks for initializer lists with elided subobject braces.
   Valid static and automatic lists should compile cleanly, excess entries
   should draw a warning, and a designator replacing an earlier unbraced
   initializer should draw a warning.
 */

struct in
{
  unsigned char x, y;
};

struct t
{
  struct in n;
  unsigned char q;
};

/* Static-storage initializers with elided braces compile cleanly. */
#ifdef TEST1
struct t a = {1, 2, 3}; /* IGNORE(GCC) */
const struct t b[] = {1, 2, 3, 4}; /* IGNORE(GCC) */
unsigned char c[2][2] = {1, 2, 3}; /* IGNORE(GCC) */
struct t d = {.n.x = 1, 2, 3};
#endif

/* Automatic initializers with elided braces compile cleanly. */
#ifdef TEST2
void f (void)
{
  struct t a = {1, 2, 3}; /* IGNORE(GCC) */
  unsigned char c[2][2] = {1, 2, 3}; /* IGNORE(GCC) */
  struct t d = {.n.x = 1, 2, 3};
  (void) a;
  (void) c;
  (void) d;
}
#endif

/* Excess entries in brace-elided initializers trigger a warning. */
#ifdef TEST3
struct t a = {1, 2, 3, 4}; /* WARNING */
#endif

#ifdef TEST4
unsigned char c[2][2] = {1, 2, 3, 4, 5}; /* WARNING */
#endif

#ifdef TEST5
void f (void)
{
  struct t a = {.n.x = 1, 2, 3, 4}; /* WARNING */
  (void) a;
}
#endif

/* A designator overriding an earlier unbraced entry triggers a warning. */
#ifdef TEST6
struct t a = {1, 2, .n.x = 3}; /* WARNING(SDCC) */ /* IGNORE(GCC) */
#endif
