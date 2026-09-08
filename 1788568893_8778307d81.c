#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
    int (*getData)(void);
    void (*setData)(int);
} Singleton;

Singleton* getInstance();
void setSingletonData(int);
int getSingletonData();

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->setData = setSingletonData;
        instance->getData = getSingletonData;
    }
    return instance;
}

void setSingletonData(int value) {
    getInstance()->data = value;
}

int getSingletonData() {
    return getInstance()->data;
}

// Problem: Generate a random number and store it in a singleton instance. Print the number when requested.

int main() {
    srand(time(NULL));
    setSingletonData(rand() % 100);
    printf("Random Number: %d\n", getSingletonData());
    return 0;
}