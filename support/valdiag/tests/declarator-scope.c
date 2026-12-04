/* declarator-scope.c

   A declaration can declare a function and, in the declarators after it,
   objects that call the function in an array length or in an initializer.
   The function is declared at these calls, so the compiler does not report
   an implicit declaration or an undefined identifier. The function and the
   objects after it are also declared where the parser looks up an identifier
   before the declaration ends, as for the operand of &*.
 */

struct pair
{
  char x, y;
};

/* a brace list for an array of structs */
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

/* an array length */
#ifdef TEST2
void f (void)
{
  int g (void), a[sizeof (g ())], b = sizeof (a);
  (void) a;
  (void) b;
}
#endif

/* an array length at file scope */
#ifdef TEST3
int g (void), a[sizeof (g ())], n = sizeof (g ()), m;
#endif

/* Warning 378 is disabled by default. Its check reads the initializers of
   pointers. */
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

/* &* looks up its operand during the parse. The operand is an object between
   two functions, an array after a function, or a call of the function that
   the declarator before it declares. */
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

/* &* after a function at file scope, where extern is the default for the
   function, and with static */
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
