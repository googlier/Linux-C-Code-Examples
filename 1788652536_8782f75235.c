#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

void incrementInstance() {
    (*getInstance())++;
}

void decrementInstance() {
    if (*getInstance() > 0) {
        (*getInstance())--;
    }
}

void printInstance() {
    printf("Instance value: %d\n", *getInstance());
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int r = rand() % 2;
        if (r == 0) {
            incrementInstance();
        } else {
            decrementInstance();
        }
    }

    printInstance();

    return 0;
}