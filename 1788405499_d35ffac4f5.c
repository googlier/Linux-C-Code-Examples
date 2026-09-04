#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int *instance = NULL;

int *getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(SIZE * sizeof(int));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Factory Design Pattern
typedef struct {
    int data;
} Data;

typedef struct {
    Data *createData(int value);
} DataFactory;

DataFactory *getFactory() {
    static DataFactory factory = {
        .createData = NULL
    };

    if (factory.createData == NULL) {
        factory.createData = (Data *(*) (int)) dlsym(RTLD_DEFAULT, "createData");
        if (factory.createData == NULL) {
            fprintf(stderr, "Failed to load createData function: %s\n", dlerror());
            exit(1);
        }
    }

    return &factory;
}

// Problem: Generate an array of random integers and find the maximum value

int main() {
    int *arr = getInstance();
    int max = arr[0];

    for (int i = 1; i < SIZE; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    printf("Max value: %d\n", max);

    freeInstance();
    return 0;
}