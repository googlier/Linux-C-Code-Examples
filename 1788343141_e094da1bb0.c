#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

void setSingletonData(int value) {
    getInstance()->data = value;
}

int getSingletonData() {
    return getInstance()->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    setSingletonData(randomValue);
    printf("Random Value: %d\n", getSingletonData());
    return 0;
}