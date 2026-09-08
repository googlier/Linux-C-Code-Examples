#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

void increment() {
    int* instance = getInstance();
    (*instance)++;
}

int getValue() {
    int* instance = getInstance();
    return *instance;
}

int main() {
    srand(time(0));
    int operations = rand() % 10 + 5;

    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            increment();
        }
    }

    printf("Value: %d\n", getValue());

    if (instance != NULL) {
        free(instance);
    }

    return 0;
}