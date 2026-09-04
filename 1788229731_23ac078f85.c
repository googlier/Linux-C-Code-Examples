#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton *instance;
} singleton;

struct Singleton* getInstance(int newData) {
    if (singleton.instance == NULL) {
        singleton.instance = &singleton;
        singleton.data = newData;
    }
    return singleton.instance;
}

void printSingletonData() {
    struct Singleton *instance = getInstance(42);
    printf("Singleton Data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));
    int randomData = rand() % ARRAY_SIZE;
    getInstance(randomData);
    printSingletonData();
    return 0;
}