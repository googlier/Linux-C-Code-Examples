#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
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

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = getInstance();
    setData(singleton, randomValue);

    printf("Random Value: %d\n", getData(singleton));

    free(singleton);
    return 0;
}