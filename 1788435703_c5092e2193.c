#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int *array;
    int size;
} RandomArray;

RandomArray* getInstance() {
    static RandomArray *instance = NULL;
    if (instance == NULL) {
        instance = (RandomArray*)malloc(sizeof(RandomArray));
        instance->array = (int*)malloc(MAX_VALUE * sizeof(int));
        instance->size = MAX_VALUE;
        srand(time(NULL));
        for(int i = 0; i < MAX_VALUE; i++) {
            instance->array[i] = rand() % 100;
        }
    }
    return instance;
}

int getRandomValue() {
    RandomArray *instance = getInstance();
    return instance->array[rand() % instance->size];
}

int main() {
    printf("Random Value: %d\n", getRandomValue());
    return 0;
}