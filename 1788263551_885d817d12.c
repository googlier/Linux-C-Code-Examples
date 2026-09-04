#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static struct RandomNumberGenerator *instance = NULL;

struct RandomNumberGenerator {
    int numbers[ARRAY_SIZE];
};

struct RandomNumberGenerator* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct RandomNumberGenerator*) malloc(sizeof(struct RandomNumberGenerator));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->numbers[i] = rand() % 100;
        }
    }
    return instance;
}

void printRandomNumbers() {
    struct RandomNumberGenerator *rng = getSingletonInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", rng->numbers[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    printRandomNumbers();
    return 0;
}