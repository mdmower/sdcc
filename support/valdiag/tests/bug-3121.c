/* bug-3121.c

   An initializer behind the last member of a struct is in excess. The
   compiler gives a warning for it when code initializes the struct, with
   designators anywhere in the list and without designators.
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

/* a designator behind an initializer without one, and more initializers
   than members */
#ifdef TEST1
void f (void)
{
  struct s v = {1, .c = 3, 4, 5}; /* WARNING */
  (void) v;
}
#endif

/* the same with as many initializers as members */
#ifdef TEST2
void f (void)
{
  struct s v = {1, .c = 3, 4}; /* WARNING */
  (void) v;
}
#endif

/* a designator for a member of a member */
#ifdef TEST3
void f (void)
{
  struct t v = {1, .n.y = 3, 4, 5}; /* WARNING */
  (void) v;
}
#endif

/* designators ahead of the initializers without one */
#ifdef TEST4
void f (void)
{
  struct s v = {.b = 2, 3, 4}; /* WARNING */
  (void) v;
}
#endif

/* no designator */
#ifdef TEST5
void f (void)
{
  struct s v = {1, 2, 3, 4}; /* WARNING */
  (void) v;
}
#endif
