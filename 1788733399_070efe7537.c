#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generate_random_number() {
    return rand() % MAX_NUM;
}

int main() {
    srand(time(0));
    int num1 = generate_random_number();
    int num2 = generate_random_number();
    printf("Random number 1: %d\n", num1);
    printf("Random number 2: %d\n", num2);
    return 0;
}