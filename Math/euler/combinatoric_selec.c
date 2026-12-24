// how many, not necessarily distinct, values of (n / r) for 1 <= n <=100, are greater than one million
#include <stdio.h>
#include <stdlib.h>

int main(void){
    int total = 0;

    for (int i = 100; i >= 23; i--){
        unsigned long long ans = 1;
        for (int j = 0; j <= i; j++ ){
            ans = (ans * (i - j)) / (j + 1);
            if (ans >= 1000000){
                total += ((i + 1) - ((j + 1) * 2));
                break;
            }
        }
    }
    printf("%i\n", total);
    return 0;
}
