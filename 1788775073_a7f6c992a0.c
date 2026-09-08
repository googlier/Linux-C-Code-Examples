#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 1;
    int sum = 0;

    for (int i = 0; i < n; i++) {
        sum += rand() % 100;
    }

    printf("Sum of %d random numbers: %d\n", n, sum);

    return 0;
}