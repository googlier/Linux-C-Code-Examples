#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
    }
    return instance;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    Singleton *singleton = getInstance(randomData);
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}