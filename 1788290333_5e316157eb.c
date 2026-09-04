#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUM 100

typedef struct {
    int* numbers;
    int count;
} NumberPool;

NumberPool* NumberPool_getInstance() {
    static NumberPool* instance = NULL;
    if (instance == NULL) {
        instance = (NumberPool*)malloc(sizeof(NumberPool));
        instance->numbers = (int*)malloc(MAX_NUM * sizeof(int));
        instance->count = 0;
        srand(time(NULL));
    }
    return instance;
}

void NumberPool_generateNumbers(NumberPool* pool) {
    for (int i = 0; i < MAX_NUM; i++) {
        pool->numbers[i] = rand() % 100 + 1;
    }
    pool->count = MAX_NUM;
}

int NumberPool_getRandomNumber() {
    NumberPool* pool = NumberPool_getInstance();
    if (pool->count > 0) {
        int index = rand() % pool->count;
        return pool->numbers[index];
    }
    return -1;
}

int main() {
    NumberPool_generateNumbers(NumberPool_getInstance());
    int randomNumber = NumberPool_getRandomNumber();
    printf("Random Number: %d\n", randomNumber);
    return 0;
}