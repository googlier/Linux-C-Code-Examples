#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*addValue)(struct Singleton*, int);
    int (*getValue)(struct Singleton*);
} Singleton;

int addValue(Singleton* instance, int value) {
    instance->data += value;
    return instance->data;
}

int getValue(Singleton* instance) {
    return instance->data;
}

Singleton* getInstance() {
    static Singleton instance = {0, addValue, getValue};
    return &instance;
}

// Problem: Generate a list of random numbers and find the maximum using the Singleton pattern

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    int* numbers = (int*)malloc(size * sizeof(int));

    for (int i = 0; i < size; i++) {
        numbers[i] = rand() % 100;
    }

    Singleton* singleton = getInstance();
    int max = numbers[0];
    for (int i = 1; i < size; i++) {
        if (singleton->getValue(singleton) < numbers[i]) {
            singleton->addValue(singleton, numbers[i] - singleton->getValue(singleton));
            max = numbers[i];
        }
    }

    printf("Random numbers: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    printf("Maximum: %d\n", max);

    free(numbers);
    return 0;
}