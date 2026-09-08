#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*) malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

void incrementInstance() {
    (*getInstance)++;
}

void decrementInstance() {
    (*getInstance)--;
}

// Problem: Implement a simple counter using the Singleton design pattern

int main() {
    srand(time(0)); // Seed for random number generation

    int choice;
    while (1) {
        printf("1. Increment\n2. Decrement\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                incrementInstance();
                printf("Current count: %d\n", *getInstance());
                break;
            case 2:
                decrementInstance();
                printf("Current count: %d\n", *getInstance());
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}