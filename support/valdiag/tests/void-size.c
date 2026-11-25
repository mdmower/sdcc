/* void-size.c

   The size of void is 1 in sizeof and in arithmetic on a pointer to
   void, as in GNU C. The compiler gives a warning for each of these
   expressions.
 */

#ifdef TEST1
void vf (void);
void *p;
unsigned char d;
unsigned char arr[sizeof (void) + 2]; /* WARNING */

void f (void)
{
  d = sizeof (void); /* WARNING */
  d = sizeof (const void); /* WARNING */
  d = sizeof (*p); /* WARNING */
  d = sizeof *p; /* WARNING */
  d = sizeof (vf ()); /* WARNING */
  d = sizeof ((void) 0); /* WARNING */
}
#endif

#ifdef TEST2
void *p, *q;
unsigned char n;

void f (void)
{
  q = p + n; /* WARNING */
  q = n + p; /* WARNING */
  q = p - n; /* WARNING */
  ++p; /* WARNING */
  --p; /* WARNING */
}
#endif

#ifdef TEST3
unsigned char buf[4];
void *p = (void *) &buf + 3; /* WARNING */
void *q = (void *) &buf - 1; /* WARNING */
#endif
