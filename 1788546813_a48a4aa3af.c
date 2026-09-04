#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int*);

void strategyA(int *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = arr[i] * 2;
    }
}

void strategyB(int *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = arr[i] * 3;
    }
}

void context(int *arr, Strategy strategy) {
    strategy(arr);
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    struct Singleton* singleton = getInstance();
    singleton->data = arr[0];

    int choice;
    printf("Choose a strategy (1 for A, 2 for B): ");
    scanf("%d", &choice);

    if (choice == 1) {
        context(arr, strategyA);
    } else if (choice == 2) {
        context(arr, strategyB);
    } else {
        printf("Invalid choice\n");
        return 1;
    }

    printf("Modified array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}