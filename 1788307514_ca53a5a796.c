#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
    int* (*getRandomData)();
} RandomData;

RandomData* getRandomDataInstance() {
    static RandomData instance = {0};
    if (instance.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = ARRAY_SIZE;
    }
    return &instance;
}

int* getRandomData() {
    RandomData* instance = getRandomDataInstance();
    int index = rand() % instance->count;
    return &instance->data[index];
}

int main() {
    int* randomData = getRandomData();
    printf("Random Data: %d\n", *randomData);
    return 0;
}