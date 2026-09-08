#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

void setData(Singleton *s, int data) {
    s->data = data;
}

int getData(Singleton *s) {
    return s->data;
}

int main() {
    srand(time(0));
    Singleton *s = getInstance();
    setData(s, rand() % 100);
    printf("Random Data: %d\n", getData(s));
    return 0;
}