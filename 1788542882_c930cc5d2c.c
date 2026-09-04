#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    int i, sum = 0;

    for(i = 1; i <= n; i++) {
        sum += i;
    }

    printf("The sum of numbers from 1 to %d is %d\n", n, sum);

    return 0;
}