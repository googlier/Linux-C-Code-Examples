#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define Singleton static
Singleton int* instance = NULL;

Singleton int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand();
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int* randomValue = getInstance();
    printf("Random Value: %d\n", *randomValue);
    return 0;
}