#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    int (*getData)();
    void (*setData)(int);
} Singleton;

Singleton *instance = NULL;
int instance_count = 0;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCE) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->getData = getData;
            instance->setData = setData;
            instance->data = 0;
            instance_count++;
        }
    }
    return instance;
}

int getData() {
    Singleton *s = getInstance();
    return s->data;
}

void setData(int value) {
    Singleton *s = getInstance();
    s->data = value;
}

int main() {
    srand(time(0));
    int value = rand() % 100;
    setData(value);
    printf("Random value: %d\n", getData());
    return 0;
}