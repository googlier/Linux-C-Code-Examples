#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();
    
    printf("Singleton Value: %d\n", singleton1->value);
    printf("Singleton Value from another pointer: %d\n", singleton2->value);
    
    if (singleton1 == singleton2) {
        printf("Both pointers point to the same instance\n");
    } else {
        printf("Both pointers point to different instances\n");
    }
    
    free(singleton1);
    free(singleton2);
    
    return 0;
}