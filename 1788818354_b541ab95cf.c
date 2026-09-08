#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define MAX_NUM 100

int generateRandomNumber(int seed) {
    srand(seed);
    return rand() % MAX_NUM;
}

int main() {
    int seed = time(NULL);
    int randomNumber = generateRandomNumber(seed);
    printf("Random Number: %d\n", randomNumber);
    return 0;
}