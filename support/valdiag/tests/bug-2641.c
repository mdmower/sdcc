/* bug-2641.c

   An initializer that reads an object is not an address constant, and an
   object with static storage duration cannot have it. The initializer of
   TEST5 crashed the compiler.
 */

struct s
{
  unsigned char a;
  unsigned char b[4];
};

unsigned char buf[8];
struct s sa[3];
unsigned char idx;
unsigned char *ptr;
struct s *sp;

#ifdef TEST1
unsigned char *const p = &buf[idx] + 1; /* ERROR */
#endif

#ifdef TEST2
unsigned char *const p = &ptr[1] + 1; /* ERROR */
#endif

#ifdef TEST3
unsigned int *const p = (unsigned int *)ptr + 1; /* ERROR */
#endif

#ifdef TEST4
unsigned char *const p = sp->b + 1; /* ERROR */
#endif

#ifdef TEST5
unsigned char *const p = &sa[idx].a; /* ERROR */
#endif

#ifdef TEST6
unsigned char *f (void)
{
  unsigned char a[4];
  static unsigned char *const p = (unsigned char *)a + 1; /* ERROR */

  return p;
}
#endif
