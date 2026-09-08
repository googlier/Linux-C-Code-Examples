#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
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
    printf("Singleton Data: %d\n", getSingletonData());
    return 0;
}