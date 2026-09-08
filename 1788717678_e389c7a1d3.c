#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
typedef struct {
    int* data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*operation)(int*);
} Strategy;

void sortAscending(int* arr) {
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        for (int j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void sortDescending(int* arr) {
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        for (int j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[i] < arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// Context Pattern
typedef struct {
    Strategy* strategy;
    int* data;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->operation(context->data);
}

int main() {
    Context context;
    context.data = getInstance()->data;

    Strategy sortASC = {sortAscending};
    Strategy sortDESC = {sortDescending};

    printf("Original Array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", context.data[i]);
    }
    printf("\n");

    setStrategy(&context, &sortASC);
    executeStrategy(&context);
    printf("Sorted in Ascending Order:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", context.data[i]);
    }
    printf("\n");

    setStrategy(&context, &sortDESC);
    executeStrategy(&context);
    printf("Sorted in Descending Order:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", context.data[i]);
    }
    printf("\n");

    free(getInstance()->data);
    return 0;
}