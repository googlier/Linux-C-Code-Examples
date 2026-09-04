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
        instance->instance = instance;
    }
    return instance;
}

void setData(Singleton* s, int data) {
    s->data = data;
}

int getData(Singleton* s) {
    return s->data;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;
    Singleton* s = getInstance();
    setData(s, randomData);
    printf("Random data: %d\n", getData(s));
    return 0;
}