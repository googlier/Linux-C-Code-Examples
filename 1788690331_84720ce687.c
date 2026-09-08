#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num1 = rand() % 100;
    int num2 = rand() % 100;

    printf("The sum of %d and %d is %d\n", num1, num2, num1 + num2);

    return 0;
}