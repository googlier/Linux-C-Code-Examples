#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*addData)(struct Singleton *, int);
    int (*getData)(struct Singleton *);
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->addData = &addData;
        instance->getData = &getData;
    }
    return instance;
}

int addData(Singleton *s, int value) {
    s->data += value;
    return s->data;
}

int getData(Singleton *s) {
    return s->data;
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    int value = rand() % 100;
    printf("Initial data: %d\n", singleton->getData(singleton));
    printf("After adding %d: %d\n", value, singleton->addData(singleton, value));
    printf("Final data: %d\n", singleton->getData(singleton));
    free(singleton);
    return 0;
}