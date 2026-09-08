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

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton* instance = getInstance(data);
    printf("Initial Data: %d\n", getData(instance));

    int newData = rand() % 100;
    setData(instance, newData);
    printf("Updated Data: %d\n", getData(instance));

    return 0;
}