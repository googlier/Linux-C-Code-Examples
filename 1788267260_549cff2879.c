#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

void setData(Singleton *s, int d) {
    s->data = d;
}

int getData(Singleton *s) {
    return s->data;
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();

    int randomData = rand() % 100;
    setData(singleton, randomData);

    printf("Random Data: %d\n", getData(singleton));

    return 0;
}