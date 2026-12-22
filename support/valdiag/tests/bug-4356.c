/* bug-4356.c

   An initializer list that leaves out the braces of a nested struct or
   array does not get a diagnostic. An initializer behind the last member
   or element is in excess, and the compiler gives a warning for it. A
   designator for a member that has an initializer replaces that
   initializer, and the compiler gives a warning for it too.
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

/* objects with static storage */
#ifdef TEST1
struct t a = {1, 2, 3}; /* IGNORE(GCC) */
const struct t b[] = {1, 2, 3, 4}; /* IGNORE(GCC) */
unsigned char c[2][2] = {1, 2, 3}; /* IGNORE(GCC) */
struct t d = {.n.x = 1, 2, 3};
#endif

/* automatic objects */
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

/* an initializer in excess */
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

/* a designator for a member that has an initializer */
#ifdef TEST6
struct t a = {1, 2, .n.x = 3}; /* WARNING(SDCC) */ /* IGNORE(GCC) */
#endif
