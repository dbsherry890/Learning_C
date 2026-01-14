#include <stdio.h>

// goal is to reverse this
char s[6] = "Sherry";

int main(void)
{
  char a[6];
  for(int i = 0; i < 6; i++) {
    a[i] = s[5-i];
  }

  printf("%s\n", a);
}
