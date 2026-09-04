#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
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

void setData(Singleton* singleton, int data) {
    singleton->data = data;
}

int getData(Singleton* singleton) {
    return singleton->data;
}

int main() {
    srand(time(0));
    int data = rand() % 100;
    Singleton* singleton = getInstance(data);
    printf("Initial Data: %d\n", getData(singleton));

    int newData = rand() % 100;
    setData(singleton, newData);
    printf("Updated Data: %d\n", getData(singleton));

    return 0;
}