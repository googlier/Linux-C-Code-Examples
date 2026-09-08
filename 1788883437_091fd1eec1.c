#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory pattern implementation
typedef struct {
    int value;
} Product;

typedef struct {
    Product* (*createProduct)(int);
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createProduct = (Product* (*)(int))malloc(sizeof(Product));
    return factory;
}

Product* createProduct(int value) {
    Product* product = (Product*)malloc(sizeof(Product));
    product->value = value;
    return product;
}

// Strategy pattern implementation
typedef struct {
    void (*execute)(int*);
} Strategy;

void bubbleSort(int* arr, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void selectionSort(int* arr, int n) {
    for (int i = 0; i < n-1; i++) {
        int minIndex = i;
        for (int j = i+1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[minIndex];
        arr[minIndex] = arr[i];
        arr[i] = temp;
    }
}

Strategy* createStrategy(int type) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (type == 0) {
        strategy->execute = bubbleSort;
    } else {
        strategy->execute = selectionSort;
    }
    return strategy;
}

// Main program
int main() {
    srand(time(0));

    Factory* factory = createFactory();
    factory->createProduct = createProduct;

    int* arr = (int*)malloc(SIZE * sizeof(int));
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    int type = rand() % 2;
    Strategy* strategy = createStrategy(type);

    printf("Unsorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    strategy->execute(arr, SIZE);

    printf("Sorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    free(factory);
    free(strategy);

    return 0;
}