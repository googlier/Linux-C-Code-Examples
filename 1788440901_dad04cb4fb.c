#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100; // Generate random data
    Singleton* instance = getInstance(data);
    printf("Singleton Data: %d\n", instance->data);
    return 0;
}