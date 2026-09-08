#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton *instance;
} *instance = NULL;

struct Singleton* getInstance(int newData) {
    if (instance == NULL) {
        instance = malloc(sizeof(struct Singleton));
        instance->data = newData;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    struct Singleton* singletonInstance = getInstance(randomData);
    printf("Singleton Data: %d\n", singletonInstance->data);
    return 0;
}