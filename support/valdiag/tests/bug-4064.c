/* bug-4064.c

   sdcc replaces the calls of an inline function with the function's body, and
   the calling convention does not apply to these calls. Assembler code in the
   body then cannot take an argument from a register or from the stack. sdcc
   warns about inline functions that contain assembler code and have a
   parameter that their C code does not read.
 */

#ifdef TEST1
/* The function from the report */
inline void gotoxy (unsigned char x, unsigned char y) /* WARNING(SDCC) */
{
  (void)x;
  (void)y;
  __asm__("nop");
}

void textframexy (unsigned char x, unsigned char y)
{
  gotoxy (x, y + 6);
}
#endif

#ifdef TEST2
/* A parameter that the body does not name */
#ifdef __SDCC
#pragma disable_warning 85
#endif
inline void f (unsigned char x) /* WARNING(SDCC) */
{
  __asm__("nop");
}
#endif

#ifdef TEST3
/* C code reads one of the two parameters. */
unsigned char g;

inline void f (unsigned char x, unsigned char y) /* WARNING(SDCC) */
{
  g = x;
  (void)y;
  __asm__("nop");
}
#endif

#ifdef TEST4
/* A static function, assembler code in a loop, and the format with __asm and
   __endasm */
static inline void f1 (unsigned char x) /* WARNING(SDCC) */
{
  (void)x;
  __asm__("nop");
}

inline void f2 (unsigned char x) /* WARNING(SDCC) */
{
  (void)x;
  for (unsigned char i = 0; i < 3; i++)
    {
      if (i)
        __asm__("nop");
    }
}

#ifdef __SDCC
inline void f3 (unsigned char x) /* WARNING(SDCC) */
{
  (void)x;
  __asm
    nop
  __endasm;
}
#endif

void c (unsigned char a)
{
  f1 (a);
}
#endif

#ifdef TEST5
/* A variable of an inner block and a parameter of another inline function
   have the name of the parameter. */
unsigned char g;

inline unsigned char twice (unsigned char x)
{
  return x + x;
}

inline void f (unsigned char x) /* WARNING(SDCC) */
{
  {
    unsigned char x = twice (3);

    g = x;
  }
  (void)x;
  __asm__("nop");
}
#endif

#ifdef TEST6
/* A later declaration with extern generates the external definition. */
inline void f (unsigned char x) /* WARNING(SDCC) */
{
  (void)x;
  __asm__("nop");
}

void c (unsigned char a)
{
  f (a);
}

extern void f (unsigned char x);
#endif

#ifdef TEST7
/* C code reads the parameter. */
unsigned char g;
unsigned char h (unsigned char);

inline void f1 (unsigned char x)
{
  g = x;
  __asm__("nop");
}

inline void f2 (unsigned char x)
{
  unsigned char i = x;

  __asm__("nop");
  g = i;
}

inline void f3 (unsigned char x)
{
  unsigned char i;

  for (i = x; i; i--)
    __asm__("nop");
}

inline void f4 (unsigned char x)
{
  unsigned char i;

  for (i = 0; i < x; i++)
    __asm__("nop");
}

inline void f5 (unsigned char x)
{
  for (; g; x--)
    __asm__("nop");
}

inline void f6 (unsigned char x)
{
  for (unsigned char i = x; i; i--)
    __asm__("nop");
}

inline void f7 (unsigned char x)
{
  while (x--)
    __asm__("nop");
}

inline void f8 (unsigned char x)
{
  __asm__("nop");
  h (x);
}

inline unsigned char f9 (unsigned char x)
{
  __asm__("nop");
  return x;
}

inline void f10 (unsigned char *p)
{
  __asm__("nop");
  *p = 0;
}

inline void f11 (unsigned char x)
{
  __asm__("nop");
  f1 (x);
}

inline void f12 (unsigned char a);

inline void f12 (unsigned char x)
{
  g = x;
  __asm__("nop");
}
#endif

#ifdef TEST8
/* sdcc does not inline functions without inline and functions with variable
   arguments. */
void f1 (unsigned char x)
{
  (void)x;
  __asm__("nop");
}

inline void f2 (unsigned char x, ...)
{
  (void)x;
  __asm__("nop");
}
#endif

#ifdef TEST9
/* Functions without assembler code of their own, and a function without
   parameters */
inline void wait (void)
{
  __asm__("nop");
}

inline void f1 (unsigned char x)
{
  (void)x;
}

inline void f2 (unsigned char x)
{
  (void)x;
  wait ();
}
#endif
