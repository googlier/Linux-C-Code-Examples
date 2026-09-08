#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setSingletonData(int data) {
    getInstance()->data = data;
}

int getSingletonData() {
    return getInstance()->data;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;
    setSingletonData(randomData);
    printf("Singleton Data: %d\n", getSingletonData());
    return 0;
}