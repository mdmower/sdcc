/* bug-3121.c

   Verify that excess initializers after the last member of an automatic
   struct produce a warning, whether or not the list uses designators.
 */

struct s
{
  unsigned char a, b, c;
};

struct in
{
  unsigned char x, y;
};

struct t
{
  unsigned char p;
  struct in n;
  unsigned char q;
};

/* Designator after a positional entry, with more entries than members. */
#ifdef TEST1
void f (void)
{
  struct s v = {1, .c = 3, 4, 5}; /* WARNING */
  (void) v;
}
#endif

/* Same total count as members, with one entry past the last member. */
#ifdef TEST2
void f (void)
{
  struct s v = {1, .c = 3, 4}; /* WARNING */
  (void) v;
}
#endif

/* Nested designator after a positional entry, with an excess entry. */
#ifdef TEST3
void f (void)
{
  struct t v = {1, .n.y = 3, 4, 5}; /* WARNING */
  (void) v;
}
#endif

/* Leading designator followed by positional entries past the end. */
#ifdef TEST4
void f (void)
{
  struct s v = {.b = 2, 3, 4}; /* WARNING */
  (void) v;
}
#endif

/* Positional initializers only, with one excess entry. */
#ifdef TEST5
void f (void)
{
  struct s v = {1, 2, 3, 4}; /* WARNING */
  (void) v;
}
#endif
