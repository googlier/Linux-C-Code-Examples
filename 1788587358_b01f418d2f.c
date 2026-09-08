#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int num1 = rand() % 100 + 1;
    int num2 = rand() % 100 + 1;

    printf("Number 1: %d\n", num1);
    printf("Number 2: %d\n", num2);

    int max = (num1 > num2) ? num1 : num2;
    int min = (num1 < num2) ? num1 : num2;

    printf("Maximum: %d\n", max);
    printf("Minimum: %d\n", min);

    return 0;
}