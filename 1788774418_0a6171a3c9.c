#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} DataHolder;

DataHolder *getInstance() {
    static DataHolder instance = {NULL, 0};
    if (instance.data == NULL) {
        instance.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*generate)(int *array, int size);
} ArrayGenerator;

void randomArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void zeroArray(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = 0;
    }
}

ArrayGenerator *getGenerator() {
    static ArrayGenerator generator = {randomArray};
    return &generator;
}

int main() {
    DataHolder *holder = getInstance();
    ArrayGenerator *generator = getGenerator();

    printf("Original Data:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");

    generator->generate(holder->data, holder->size);

    printf("Modified Data:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", holder->data[i]);
    }
    printf("\n");

    free(holder->data);

    return 0;
}