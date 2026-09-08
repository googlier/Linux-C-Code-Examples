#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void sortAscending(int* arr) {
    for(int i = 0; i < SIZE - 1; i++) {
        for(int j = 0; j < SIZE - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void sortDescending(int* arr) {
    for(int i = 0; i < SIZE - 1; i++) {
        for(int j = 0; j < SIZE - i - 1; j++) {
            if(arr[j] < arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Context
typedef struct {
    Strategy* strategy;
    int data[SIZE];
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->data);
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy ascending = {sortAscending};
    Strategy descending = {sortDescending};

    // Initialize data
    for(int i = 0; i < SIZE; i++) {
        context.data[i] = rand() % 100;
    }

    // Set strategy
    int choice = rand() % 2;
    if(choice == 0) {
        setStrategy(&context, &ascending);
    } else {
        setStrategy(&context, &descending);
    }

    // Execute strategy
    executeStrategy(&context);

    // Print result
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", context.data[i]);
    }
    printf("\n");

    return 0;
}