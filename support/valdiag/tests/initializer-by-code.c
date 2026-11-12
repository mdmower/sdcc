/* initializer-by-code.c

   Diagnostics for static-storage initializers computed by startup code.
   Global initializer code runs outside any function, so mcs51 cannot
   allocate spill locations for it and rejects such initializers.
 */

struct s { char a; int b[3]; };

extern char x, y;
extern char ar[4];
extern char ar2[2][3];
extern struct s st, sta[2];
extern int vi;
void fn (void);

/* An 8-byte sum requires a spill location on mcs51. */
#ifdef TEST1
#ifdef __SDCC_mcs51
unsigned long long a = (unsigned long long)(unsigned)&x + (unsigned)&y; /* ERROR(SDCC_mcs51) */
#endif
#endif

/* Logical AND produces a bit result that spills on mcs51 unless
   --stack-auto is active. */
#ifdef TEST2
#ifdef __SDCC_mcs51
int a = &ar[1] && &ar[2]; /* ERROR(SDCC_mcs51 && !SDCC_STACK_AUTO) */
#endif
#endif

/* Storing into __idata requires a pointer alongside the 8-byte sum,
   forcing a spill on mcs51. */
#ifdef TEST3
#ifdef __SDCC_mcs51
__idata unsigned long long a = (unsigned long long)&x + 1; /* ERROR(SDCC_mcs51) */
#endif
#endif

/* Valid address constants compile without diagnostics on all ports. */
#ifdef TEST4
char *p1 = &ar[1];
char *p2 = ar + 2;
char *p3 = 2 + ar;
char *p4 = ar + 1 + 1;
char *p5 = &ar2[1][2];
int *p6 = &st.b[1];
int *p7 = &sta[1].b[2];
char *p8 = &(sta + 1)->a;
char *p9 = (char *)&st + sizeof (int);
const char *p10 = "abc" + 1;
void (*p11) (void) = fn;

char *f (void)
{
  static char *p = &ar[1];

  return p;
}
#endif

/* These startup-computed initializers compile cleanly under the mcs51
   small model. */
#ifdef TEST5
#if defined (__SDCC_mcs51) && defined (__SDCC_MODEL_SMALL)
char e = ar[1];
int m = vi & 1;
char *p = &ar[vi];
int c = (&x == &y) ? 1 : 2;
unsigned long long w = (unsigned long long)&x + 1;
#endif
#endif

/* A conditional initializer on a local static variable must not trigger
   a missing-return warning in a non-void function. */
#ifdef TEST6
int f (void)
{
  static int a = (&x == &y) ? 1 : 2;

  return a;
}
#endif
