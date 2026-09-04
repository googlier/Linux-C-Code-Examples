#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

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

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100 + 1;
    printf("Random value: %d\n", randomValue);

    for (int i = 0; i < randomValue; i++) {
        incrementInstance();
    }

    printf("Instance count: %d\n", *getInstance());

    free(instance);
    return 0;
}