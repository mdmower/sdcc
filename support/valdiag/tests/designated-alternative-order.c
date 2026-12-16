/* designated-alternative-order.c

   Check diagnostics for union initializer lists with designators.
   Undesignated entries after a designator for a later union alternative
   continue into the next subobject without a warning, and a designator
   for another alternative replaces earlier initializers without a
   warning. Entries past the last subobject or union member trigger a
   warning.
 */

union word
{
  unsigned int raw;
  struct
  {
    unsigned char lo, hi;
  };
};

struct pair
{
  unsigned char p;
  union
  {
    unsigned int raw;
    struct
    {
      unsigned char lo, hi;
    };
  };
  unsigned char q;
};

/* This union has no anonymous struct or union member. */
union two
{
  unsigned int raw;
  unsigned char c;
};

#ifdef TEST1
union word a = {.lo = 0x34, 0x12};
const union word b = {.lo = 0x34, 0x12};
struct pair c = {1, .lo = 0x34, 0x12, 9};
#endif

#ifdef TEST2
union word a = {.raw = 0x0101, .lo = 2};
struct pair c = {1, .hi = 0x56, .raw = 0x1234, 9};
#endif

#ifdef TEST3
union word a = {.lo = 0x34, 0x12, 5}; /* WARNING */
#endif

#ifdef TEST4
const struct pair c = {1, .lo = 0x34, 0x12, 9, 5}; /* WARNING */
#endif

#ifdef TEST5
struct pair c = {1, {.lo = 0x34, 0x12, 5}, 9}; /* WARNING */
#endif

#ifdef TEST6
union two a = {.raw = 0x0101, .c = 2};
const union two b = {0x0101, .c = 2};
#endif

#ifdef TEST7
void f (void)
{
  union two v = {.c = 2, 5}; /* WARNING */
  (void) v;
}
#endif
