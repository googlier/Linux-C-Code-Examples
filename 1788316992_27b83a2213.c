#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->instance = instance;
            instance->data = rand() % 100;
        }
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();
    
    if (singleton1 == singleton2) {
        printf("Singleton pattern works. Data: %d\n", singleton1->data);
    } else {
        printf("Singleton pattern failed.\n");
    }
    
    free(singleton1);
    return 0;
}