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
        instance->data = 0;
    }
    return instance;
}

void setData(Singleton* singleton, int data) {
    singleton->data = data;
}

int getData(Singleton* singleton) {
    return singleton->data;
}

void freeSingleton(Singleton* singleton) {
    free(singleton);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    setData(singleton, rand() % 100);
    printf("Random data: %d\n", getData(singleton));

    freeSingleton(singleton);

    return 0;
}