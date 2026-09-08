#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern Implementation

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

void setData(int newData) {
    getInstance()->data = newData;
}

int getData() {
    return getInstance()->data;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    setData(randomData);
    printf("Random Data: %d\n", getData());

    return 0;
}