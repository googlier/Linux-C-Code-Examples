#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int * getInstance() {
    if (instance == NULL) {
        instance = (int*) malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

void incrementInstance() {
    (*getInstance())++;
}

void decrementInstance() {
    (*getInstance())--;
}

void printInstance() {
    printf("Instance value: %d\n", *getInstance());
}

int main() {
    srand(time(NULL));
    int operations = rand() % 10 + 1;

    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            incrementInstance();
        } else {
            decrementInstance();
        }
    }

    printInstance();
    free(instance);
    return 0;
}