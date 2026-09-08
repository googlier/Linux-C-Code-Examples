#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
static int* singletonInstance = NULL;

int* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (int*)malloc(sizeof(int));
        *singletonInstance = rand() % MAX;
    }
    return singletonInstance;
}

int main() {
    srand(time(NULL));

    int* instance1 = getInstance();
    int* instance2 = getInstance();

    if (*instance1 == *instance2) {
        printf("Singleton pattern works correctly. Both instances have the same value: %d\n", *instance1);
    } else {
        printf("Singleton pattern does not work correctly.\n");
    }

    free(singletonInstance);
    return 0;
}