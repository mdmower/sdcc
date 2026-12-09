/* bug-4064.c

   Verify that sdcc warns on inline functions containing inline assembler
   when a parameter is unused in C code (or only cast to void), since
   inlined calls do not apply the calling convention.
 */

#ifdef TEST1
/* Two void-cast parameters in a called inline function with inline assembler. */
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
/* Parameter not referenced anywhere in the body. */
#ifdef __SDCC
#pragma disable_warning 85
#endif
inline void f (unsigned char x) /* WARNING(SDCC) */
{
  __asm__("nop");
}
#endif

#ifdef TEST3
/* One parameter used in C code and another only cast to void. */
unsigned char g;

inline void f (unsigned char x, unsigned char y) /* WARNING(SDCC) */
{
  g = x;
  (void)y;
  __asm__("nop");
}
#endif

#ifdef TEST4
/* Static inline function, inline assembler nested in a loop,
   and __asm/__endasm syntax. */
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
/* A local variable shadowing the parameter and an inlined callee
   parameter of the same name must not count as uses. */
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
/* Later extern declaration emits the function without a second warning. */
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
/* Parameters used in C expressions and control flow; no warning expected. */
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
/* Non-inline and variadic functions are not inlined; no warning expected. */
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
/* Inline functions with no parameters, no inline assembler, or inline
   assembler only from a callee; no warning expected. */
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
