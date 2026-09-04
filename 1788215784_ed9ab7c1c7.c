#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getValue)();
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->getValue = () => { return instance->value; };
    }
    return instance;
}

void setValue(int val) {
    instance->value = val;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance

int main() {
    srand(time(NULL));
    int randomValue = rand() % ARRAY_SIZE + 1;
    setValue(randomValue);

    Singleton* singleton = getInstance();
    printf("Random number stored in singleton: %d\n", singleton->getValue());

    return 0;
}