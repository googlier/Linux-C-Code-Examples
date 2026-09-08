#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 5

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
    int (*generateRandomNumber)();
} RandomNumberGenerator;

RandomNumberGenerator* randomNumberGenerator = NULL;

RandomNumberGenerator* getRandomNumberGenerator() {
    if (randomNumberGenerator == NULL) {
        randomNumberGenerator = (RandomNumberGenerator*)malloc(sizeof(RandomNumberGenerator));
        if (randomNumberGenerator != NULL) {
            randomNumberGenerator->count = 0;
            srand(time(NULL));
            randomNumberGenerator->generateRandomNumber = generateRandomNumber;
        }
    }
    return randomNumberGenerator;
}

int generateRandomNumber() {
    RandomNumberGenerator* rng = getRandomNumberGenerator();
    if (rng->count >= MAX_NUMBERS) {
        return -1; // No more numbers can be generated
    }
    rng->numbers[rng->count++] = rand() % 100;
    return rng->numbers[rng->count - 1];
}

int main() {
    int num;
    int uniqueNumbers[MAX_NUMBERS];
    int uniqueCount = 0;

    while (uniqueCount < MAX_NUMBERS) {
        num = generateRandomNumber();
        if (num != -1) {
            int i;
            for (i = 0; i < uniqueCount; i++) {
                if (uniqueNumbers[i] == num) {
                    break;
                }
            }
            if (i == uniqueCount) {
                uniqueNumbers[uniqueCount++] = num;
            }
        }
    }

    printf("Unique random numbers generated:\n");
    for (int i = 0; i < uniqueCount; i++) {
        printf("%d ", uniqueNumbers[i]);
    }
    printf("\n");

    return 0;
}