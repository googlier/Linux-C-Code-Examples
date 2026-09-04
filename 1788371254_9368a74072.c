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
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = ARRAY_SIZE;
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    int value;
} Product;

Product* createProduct(int value) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = value;
    return product;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void sortAscending(int* data) {
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        for (int j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (data[j] > data[j + 1]) {
                int temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

void sortDescending(int* data) {
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        for (int j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (data[j] < data[j + 1]) {
                int temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

void printArray(int* data, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    int* data = singleton->data;

    printf("Original Array: ");
    printArray(data, ARRAY_SIZE);

    Strategy* ascendingStrategy = (Strategy*)malloc(sizeof(Strategy));
    ascendingStrategy->execute = sortAscending;

    Strategy* descendingStrategy = (Strategy*)malloc(sizeof(Strategy));
    descendingStrategy->execute = sortDescending;

    ascendingStrategy->execute(data);
    printf("Array Sorted in Ascending Order: ");
    printArray(data, ARRAY_SIZE);

    descendingStrategy->execute(data);
    printf("Array Sorted in Descending Order: ");
    printArray(data, ARRAY_SIZE);

    free(ascendingStrategy);
    free(descendingStrategy);

    return 0;
}