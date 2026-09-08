#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getInstance)() (int);
} Singleton;

Singleton* instance = NULL;

int getInstance(int val) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = val;
    }
    return instance->value;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    int result = getInstance(randomValue);
    printf("Random Value: %d\n", result);
    return 0;
}