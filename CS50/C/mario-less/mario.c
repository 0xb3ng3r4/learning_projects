#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int n;
    //The number cant be higher than 8 so we need to make a loop to repromt if input is outside of range
    do
    {
    //Here we get the number
    n = get_int("size: ");
    }
    //While number is between 1-8
    while (n <= 0 || n >= 9);
//for each row
for (int i = 1; i <= n; i++) {
  for (int d = 1; d <= n - i; d++){
    printf(" ");
  }
  for (int j = 1; j <= i; j++){
  printf("#");
  }
  printf("\n");
}
}