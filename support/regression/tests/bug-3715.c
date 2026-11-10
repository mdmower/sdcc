/* bug-3715.c
   Check that __has_attribute, __has_cpp_attribute, and __has_c_attribute
   evaluate in #if directives and return 0 for unknown attributes.
 */

#include <testfwk.h>

/* Exercise the #ifndef fallback idiom with an attribute query. */
#ifndef __has_attribute
#define __has_attribute(x) 0
#endif

#if __has_attribute(always_inline)
#define ATTR_ALWAYS_INLINE __attribute__((always_inline))
#else
#define ATTR_ALWAYS_INLINE
#endif

/* Query multiple attributes in sequence under a single guard. */
#if defined(__has_attribute)
#  if __has_attribute(unused)
#    define ATTR_UNUSED __attribute__((unused))
#  endif
#  if !defined(ATTR_NODISCARD) && __has_attribute(warn_unused_result)
#    define ATTR_NODISCARD __attribute__((warn_unused_result))
#  endif
#endif

/* Query a standard C attribute with __has_c_attribute. */
#if !defined(ATTR_NODISCARD) && defined(__has_c_attribute)
#  if __has_c_attribute(nodiscard)
#    define ATTR_NODISCARD [[nodiscard]]
#  endif
#endif

#ifndef ATTR_UNUSED
#  define ATTR_UNUSED
#endif
#ifndef ATTR_NODISCARD
#  define ATTR_NODISCARD
#endif

/* Verify that an unknown attribute evaluates to 0 under all three macros. */
#if __has_attribute(sdcc_bug_3715) || __has_attribute (__sdcc_bug_3715__)
#  define UNKNOWN_GNU 1
#else
#  define UNKNOWN_GNU 0
#endif

#ifdef __has_cpp_attribute
#  if __has_cpp_attribute(sdcc_bug_3715)
#    define UNKNOWN_CPP 1
#  endif
#endif
#ifndef UNKNOWN_CPP
#  define UNKNOWN_CPP 0
#endif

#ifdef __has_c_attribute
#  if __has_c_attribute(sdcc_bug_3715) || __has_c_attribute ( sdcc_bug_3715 )
#    define UNKNOWN_STD 1
#  endif
/* Scoped attribute names require C23 for the :: token. */
#  if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#    if __has_c_attribute(sdcc_bug_3715::unknown)
#      define UNKNOWN_STD 1
#    endif
#  endif
#endif
#ifndef UNKNOWN_STD
#  define UNKNOWN_STD 0
#endif

ATTR_NODISCARD static unsigned char
three (void)
{
  return 3;
}

static inline ATTR_ALWAYS_INLINE unsigned char
twice (unsigned char c)
{
  return c * 2;
}

static unsigned char
first (unsigned char a, ATTR_UNUSED unsigned char b)
{
  return a;
}

void
testBug (void)
{
  ASSERT (twice (three ()) == 6);
  ASSERT (first (4, 5) == 4);

  ASSERT (!UNKNOWN_GNU);
  ASSERT (!UNKNOWN_CPP);
  ASSERT (!UNKNOWN_STD);
}

/* Test __has_builtin with port-independent built-ins and unknown
   names, falling back when a built-in is not reported. */
#ifdef __has_builtin
#  if __has_builtin(__builtin_offsetof)
#    define OFFSETOF(s, m) __builtin_offsetof (s, m)
#  endif
#  if __has_builtin(__builtin_unreachable)
#    define UNREACHABLE() __builtin_unreachable ()
#  endif
#  if __has_builtin(__builtin_sdcc_bug_3715) || __has_builtin ( sdcc_bug_3715 )
#    define UNKNOWN_BUILTIN 1
#  endif
#endif

#ifdef OFFSETOF
#  define HAS_OFFSETOF 1
#else
#  define HAS_OFFSETOF 0
#  include <stddef.h>
#  define OFFSETOF(s, m) offsetof (s, m)
#endif
#ifdef UNREACHABLE
#  define HAS_UNREACHABLE 1
#else
#  define HAS_UNREACHABLE 0
#  define UNREACHABLE()
#endif
#ifndef UNKNOWN_BUILTIN
#  define UNKNOWN_BUILTIN 0
#endif

struct pair
{
  unsigned char a;
  unsigned char b;
};

static unsigned char
upToThree (unsigned char c)
{
  if (c > 3)
    UNREACHABLE ();
  return c;
}

void
testBuiltin (void)
{
  ASSERT (OFFSETOF (struct pair, b) == 1);
  ASSERT (upToThree (2) == 2);

  ASSERT (!UNKNOWN_BUILTIN);
#ifdef __SDCC
  /* SDCC provides both built-ins on every port. */
  ASSERT (HAS_OFFSETOF);
  ASSERT (HAS_UNREACHABLE);
#endif
}
