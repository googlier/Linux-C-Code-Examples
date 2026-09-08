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
    Singleton* instance = getInstance(newData);
    instance->data = newData;
}

int getSingletonData() {
    Singleton* instance = getInstance(0);
    return instance->data;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    setSingletonData(randomData);
    printf("Random data: %d\n", getSingletonData());

    return 0;
}