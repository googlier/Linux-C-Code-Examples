#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    int (*readData)();
} Singleton;

Singleton* singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->data = rand() % 100;
        singletonInstance->readData = (int (*)())(&singletonInstance->data);
    }
    return singletonInstance;
}

int readData() {
    Singleton* instance = getInstance();
    return instance->readData();
}

int main() {
    srand(time(0));
    int data = readData();
    printf("Data: %d\n", data);
    return 0;
}