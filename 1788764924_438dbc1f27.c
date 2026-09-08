#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;

    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->value = rand() % 100;
        }
        return instance;
    }

    void displayValue() {
        printf("Singleton Value: %d\n", value);
    }
};

struct Singleton* Singleton::instance = NULL;

// Strategy Pattern
typedef void (*Strategy)(int*);

void strategyA(int* arr) {
    int temp;
    for (int i = 0; i < ARRAY_SIZE / 2; i++) {
        temp = arr[i];
        arr[i] = arr[ARRAY_SIZE - i - 1];
        arr[ARRAY_SIZE - i - 1] = temp;
    }
}

void strategyB(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = arr[i] * 2;
    }
}

void context(Strategy s, int* arr) {
    s(arr);
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = Singleton::getInstance();
    singleton->displayValue();

    // Strategy Pattern Usage
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    context(strategyA, arr);
    printf("Array after Strategy A: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    context(strategyB, arr);
    printf("Array after Strategy B: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}