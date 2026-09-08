#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonInstance Singleton* getInstance()

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

void printData() {
    SingletonInstance->data = rand() % 100;
    printf("Data: %d\n", SingletonInstance->data);
}

int main() {
    srand(time(NULL));
    printData();
    return 0;
}