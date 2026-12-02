/* bug-2641.c
   Address constants as initializers of pointers whose initial values are
   data, in forms that initPointer() does not list, such as &s + 1,
   (char *)array + 3, &array[1] + 1, s.member + 1, and a row of a
   two-dimensional array. The compiler reported that they are not
   constant, and three of them crashed it.
 */

#include <testfwk.h>

#ifdef __SDCC_mcs51
#define XDATA __xdata
#else
#define XDATA
#endif

struct s
{
  unsigned char a;
  unsigned char b[4];
  unsigned int w[2];
};

XDATA unsigned char buf[8];
XDATA unsigned int wbuf[4];
XDATA unsigned char rows[2][3];
XDATA struct s st;
XDATA struct s sa[3];
unsigned char inData[3];
const unsigned char fixed[4] = {10, 11, 12, 13};

/* the forms of the ticket */
void *v1 = &st + 1;
void *v2 = (void *)(st.b + 1);
void *v3 = (st.b + 1);

unsigned char *p1 = (unsigned char *)buf + 3;
unsigned char *p2 = &buf[1] + 1;

unsigned char *const bytes[] = {
  (unsigned char *)buf + 3,
  (unsigned char *)(buf + 3),
  (unsigned char *)wbuf + 3,
  &((unsigned char *)wbuf)[3],
  &buf[1] + 1,
  &buf[3] - 1,
  1 + &buf[1],
  &buf[1] - 1 + 3,
  (unsigned char *)(buf + 1) - 1,
  (unsigned char *)(void *)(buf + 1) + 1,
  (unsigned char *)((unsigned int *)buf + 1) + 1,
  (unsigned char *)&wbuf[1] + 1,
  rows[1],
  *(rows + 1) + 2,
  &rows[1][1] + 1,
  &inData[1] + 1
};

unsigned char *const members[] = {
  st.b + 1,
  &st.b[1] + 1,
  &st.b[3] - 2,
  (&st)->b + 1,
  sa[1].b + 2,
  &(&sa[0] + 1)->a,
  &(sa + 2)->b[1],
  &(sa + 1)[1].a,
  &(*(sa + 1)).a
};

const unsigned char *const inCode[] = {
  (const unsigned char *)fixed + 2,
  &fixed[1] + 2
};

const char *const inString[] = {
  (const char *)"abcdef" + 2
};

const struct
{
  struct s *next;
  unsigned int *word;
  unsigned int *word2;
  unsigned char (*row)[3];
  unsigned char **ptr;
  void *end;
} others = {
  &sa[1] + 1,
  &st.w[0] + 1,
  sa[2].w + 1,
  &rows[0] + 1,
  &p1 + 1,
  &st + 1
};

unsigned int XDATA *const absolute[] = {
  (unsigned int XDATA *)0x1200 + 1,
  (unsigned int XDATA *)0x1200 - 1
};
unsigned char XDATA *const absoluteMember = &((struct s XDATA *)0x1200 + 1)->b[1];

void
testTicket (void)
{
  ASSERT (v1 == (void *)(&st + 1));
  ASSERT (v2 == (void *)&st.b[1]);
  ASSERT (v3 == (void *)&st.b[1]);
  ASSERT (p1 == &buf[3]);
  ASSERT (p2 == &buf[2]);
}

void
testArray (void)
{
  unsigned char *w = (unsigned char *)wbuf;
  static unsigned char *const inFunction = (unsigned char *)buf + 5;

  ASSERT (bytes[0] == &buf[3]);
  ASSERT (bytes[1] == &buf[3]);
  ASSERT (bytes[2] == &w[3]);
  ASSERT (bytes[3] == &w[3]);
  ASSERT (bytes[4] == &buf[2]);
  ASSERT (bytes[5] == &buf[2]);
  ASSERT (bytes[6] == &buf[2]);
  ASSERT (bytes[7] == &buf[3]);
  ASSERT (bytes[8] == &buf[0]);
  ASSERT (bytes[9] == &buf[2]);
  ASSERT (bytes[10] == &buf[sizeof (unsigned int) + 1]);
  ASSERT (bytes[11] == &w[sizeof (unsigned int) + 1]);
  ASSERT (bytes[12] == &rows[1][0]);
  ASSERT (bytes[13] == &rows[1][2]);
  ASSERT (bytes[14] == &rows[1][2]);
  ASSERT (bytes[15] == &inData[2]);
  ASSERT (inFunction == &buf[5]);
}

void
testMember (void)
{
  ASSERT (members[0] == &st.b[1]);
  ASSERT (members[1] == &st.b[2]);
  ASSERT (members[2] == &st.b[1]);
  ASSERT (members[3] == &st.b[1]);
  ASSERT (members[4] == &sa[1].b[2]);
  ASSERT (members[5] == &sa[1].a);
  ASSERT (members[6] == &sa[2].b[1]);
  ASSERT (members[7] == &sa[2].a);
  ASSERT (members[8] == &sa[1].a);
}

void
testOther (void)
{
  ASSERT (inCode[0] == &fixed[2]);
  ASSERT (*inCode[0] == 12);
  ASSERT (inCode[1] == &fixed[3]);
  ASSERT (*inCode[1] == 13);
  ASSERT (inString[0][-2] == 'a');
  ASSERT (inString[0][0] == 'c');

  ASSERT (others.next == &sa[2]);
  ASSERT (others.word == &st.w[1]);
  ASSERT (others.word2 == &sa[2].w[1]);
  ASSERT (others.row == &rows[1]);
  ASSERT ((unsigned char *)others.ptr == (unsigned char *)&p1 + sizeof (p1));
  ASSERT (others.end == (void *)(&st + 1));

  ASSERT (absolute[0] == (unsigned int XDATA *)(0x1200 + sizeof (unsigned int)));
  ASSERT (absolute[1] == (unsigned int XDATA *)(0x1200 - sizeof (unsigned int)));
  ASSERT (absoluteMember == (unsigned char XDATA *)(0x1200 + sizeof (struct s) + 2));
}
