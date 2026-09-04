#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    int (*getData)(void);
    void (*setData)(int);
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->getData = getData;
        instance->setData = setData;
    }
    return instance;
}

int getData() {
    return instance->data;
}

void setData(int value) {
    instance->data = value;
}

// Problem: Implement a function that generates a random number between 1 and 100 and updates the singleton instance data with it

void updateSingletonData() {
    int randomNumber = rand() % 100 + 1;
    setData(randomNumber);
}

int main() {
    srand(time(NULL));
    updateSingletonData();
    printf("Singleton data updated to: %d\n", getData());
    return 0;
}