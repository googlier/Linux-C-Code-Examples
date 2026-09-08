#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num1 = rand() % 100;
    int num2 = rand() % 100;
    int result = num1 + num2;
    printf("The result of adding %d and %d is %d\n", num1, num2, result);
    return 0;
}