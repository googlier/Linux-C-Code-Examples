#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

void destroyInstance() {
    Singleton* instance = getInstance(0);
    if (instance->instance == instance) {
        free(instance);
        instance->instance = NULL;
    }
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;
    Singleton* singleton = getInstance(randomData);
    printf("Singleton Data: %d\n", singleton->data);
    destroyInstance();
    return 0;
}