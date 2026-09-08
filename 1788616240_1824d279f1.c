#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define SINGLETON getInstance()

typedef struct {
    int data;
    struct Singleton *instance;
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
    printf("Data: %d\n", SINGLETON->data);
}

int main() {
    srand(time(NULL));

    printData();
    printData();

    return 0;
}