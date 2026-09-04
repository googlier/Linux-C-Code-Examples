#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(0));
    int min = 1;
    int max = 100;
    int randomNumber = generateRandomNumber(min, max);
    printf("Random Number between %d and %d: %d\n", min, max, randomNumber);
    return 0;
}