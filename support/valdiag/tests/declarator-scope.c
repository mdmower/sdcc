/* declarator-scope.c

   Check that a declaration mixing function and object declarators compiles
   without diagnostics when later declarators call an earlier function in an
   initializer or array length, or apply &* to a function call or an earlier
   object.
 */

struct pair
{
  char x, y;
};

/* Call earlier function declarators inside brace initializers for struct arrays. */
#ifdef TEST1
void f (void)
{
  struct pair h (void), c[1] = {h ()}, d = {1, 2};
  struct pair *hp (void), e[1] = {*hp ()}, *q = e;
  (void) c;
  (void) d;
  (void) q;
}
#endif

/* Use an earlier function declarator in a block-scope array length. */
#ifdef TEST2
void f (void)
{
  int g (void), a[sizeof (g ())], b = sizeof (a);
  (void) a;
  (void) b;
}
#endif

/* Use an earlier function declarator in a file-scope array length. */
#ifdef TEST3
int g (void), a[sizeof (g ())], n = sizeof (g ()), m;
#endif

/* Enable warning 378 (off by default), which inspects pointer initializers
   that reference an earlier function declarator. */
#ifdef TEST4
#ifdef __SDCC
#pragma enable_warning 378
#endif
int *g0 (void), *(*fp0) (void) = g0, n0;

void f (void)
{
  int *g (void), *p = g (), *(*fp) (void) = g, n = 1;
  (void) p;
  (void) fp;
  (void) n;
}
#endif

/* Apply &* during parsing to an object between two functions, an array after
   a function, and a call to the preceding function declarator. */
#ifdef TEST5
static int a[4];

void f (void)
{
  int g (void), *p = a, h (void), *q = &*p, k = g () + h ();
  struct pair hs (void), c[1] = {hs ()}, *r = &*c;
  int *gp (void), *s = &*gp ();
  (void) q;
  (void) k;
  (void) r;
  (void) s;
}
#endif

/* Apply &* after file-scope function declarators, both with default extern
   and with static. */
#ifdef TEST6
int g (void), a[4], h (void), *q = &*a;
static int s (void), x[2] = {1, 2}, *r = &*x;

static int s (void)
{
  return x[0] + *r;
}

int f (void)
{
  return s ();
}
#endif
