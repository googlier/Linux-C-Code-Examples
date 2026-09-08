#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
        instance->instance = instance;
    }
    return instance;
}

void setSingletonData(int newData) {
    getInstance(newData)->data = newData;
}

int getSingletonData() {
    return getInstance(0)->data;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    setSingletonData(randomData);

    printf("Random Data: %d\n", getSingletonData());

    return 0;
}