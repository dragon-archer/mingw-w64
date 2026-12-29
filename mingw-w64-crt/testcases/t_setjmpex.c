#if defined(__i386__) || defined(__SEH__)
#  define TEST_SETJMPEX
#  include "t_setjmp.c"
#else
int main(void)
{
  return 77; /* setjmpex.h requires SEH outside i386. */
}
#endif
