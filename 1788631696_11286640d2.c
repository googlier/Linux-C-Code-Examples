#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generate_random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(0));
    int min = 1, max = MAX_NUM;
    int random_number = generate_random_number(min, max);
    printf("Random number between %d and %d: %d\n", min, max, random_number);
    return 0;
}