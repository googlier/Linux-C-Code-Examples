#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
typedef struct {
    int* array;
    int size;
} DataHolder;

DataHolder* instance = NULL;

DataHolder* getInstance() {
    if (instance == NULL) {
        instance = (DataHolder*)malloc(sizeof(DataHolder));
        instance->array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance->size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->array[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory Method Pattern
typedef struct {
    void (*generate)(int*);
} Generator;

void generateRandom(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
}

void generateSorted(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i;
    }
}

Generator* getGenerator(int type) {
    static Generator generators[2] = {
        {generateRandom},
        {generateSorted}
    };
    return &generators[type];
}

int main() {
    DataHolder* holder = getInstance();
    int* array = holder->array;
    int size = holder->size;

    printf("Original array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    Generator* generator = getGenerator(1);
    generator->generate(array);

    printf("Sorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    free(array);
    free(holder);

    return 0;
}