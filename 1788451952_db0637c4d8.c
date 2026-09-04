#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 100000
#define MAX_VALUE 1000

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX_VALUE;
    return &instance;
}

// Factory Pattern Implementation
typedef struct {
    void (*generate)(int*);
} Generator;

void generateRandomArray(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % MAX_VALUE;
    }
}

void generateSortedArray(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i;
    }
}

Generator* getGenerator(int type) {
    static Generator generator;
    if (type == 0) {
        generator.generate = generateRandomArray;
    } else {
        generator.generate = generateSortedArray;
    }
    return &generator;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Generator* generator = getGenerator(rand() % 2);
    int array[ARRAY_SIZE];
    generator->generate(array);

    // Example of using the array
    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += array[i];
    }
    printf("Sum of Array: %d\n", sum);

    return 0;
}