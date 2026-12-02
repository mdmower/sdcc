/* designated-alternative-order.c

   Diagnostics for an initializer list that has a designator for a member
   of a later union alternative. An initializer without a designator behind
   it is for the next member of that alternative and is not in excess. An
   initializer for a member of another alternative replaces the
   initializers ahead of it.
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

#ifdef TEST1
union word a = {.lo = 0x34, 0x12};
const union word b = {.lo = 0x34, 0x12};
struct pair c = {1, .lo = 0x34, 0x12, 9};
#endif

#ifdef TEST2
union word a = {.raw = 0x0101, .lo = 2}; /* WARNING(SDCC) */
struct pair c = {1, .hi = 0x56, .raw = 0x1234, 9}; /* WARNING(SDCC) */
#endif

#ifdef TEST3
union word a = {.lo = 0x34, 0x12, 5}; /* WARNING */
#endif
