#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITERATIONS 1000

typedef struct {
    int* array;
    int size;
} ArrayHolder;

ArrayHolder* ArrayHolderInstance = NULL;

ArrayHolder* GetArrayHolderInstance() {
    if (ArrayHolderInstance == NULL) {
        ArrayHolderInstance = (ArrayHolder*)malloc(sizeof(ArrayHolder));
        ArrayHolderInstance->array = (int*)malloc(MAX_ITERATIONS * sizeof(int));
        ArrayHolderInstance->size = 0;
    }
    return ArrayHolderInstance;
}

void AddToArray(int value) {
    ArrayHolder* instance = GetArrayHolderInstance();
    if (instance->size < MAX_ITERATIONS) {
        instance->array[instance->size] = value;
        instance->size++;
    }
}

int GetArraySize() {
    ArrayHolder* instance = GetArrayHolderInstance();
    return instance->size;
}

int GetArrayValue(int index) {
    ArrayHolder* instance = GetArrayHolderInstance();
    if (index >= 0 && index < instance->size) {
        return instance->array[index];
    }
    return -1;
}

// Problem: Implement a program that generates random integers, stores them in a singleton array holder, and calculates the average of the stored integers after a certain number of iterations.

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        int randomValue = rand() % 1000;
        AddToArray(randomValue);
    }

    int size = GetArraySize();
    if (size > 0) {
        int sum = 0;
        for (int i = 0; i < size; i++) {
            sum += GetArrayValue(i);
        }
        float average = (float)sum / size;
        printf("Average: %.2f\n", average);
    } else {
        printf("No values stored.\n");
    }

    free(GetArrayHolderInstance()->array);
    free(GetArrayHolderInstance());

    return 0;
}