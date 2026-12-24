// We need to find the difference between the sum
// of the squares of the first one hundred natural numbers
// and the square of the sum
#include <stdio.h>

int main() {
    // sum of the squares of the first 100 natural numbers
    unsigned int sum_squares = 0;
    for (int i = 1; i <= 100; i++){
        sum_squares += i * i;
    }
    // square of the sum of the first 100 natural numbers
    unsigned int square_sum = 0;
    for (int i = 1; i <= 100; i++){
        square_sum += i;
    }
    square_sum = square_sum * square_sum;
    printf("%u\n", square_sum - sum_squares);
    return 0;
}
