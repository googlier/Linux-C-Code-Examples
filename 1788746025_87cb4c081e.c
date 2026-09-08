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
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();
    
    printf("Singleton 1 data: %d\n", singleton1->data);
    printf("Singleton 2 data: %d\n", singleton2->data);
    
    if (singleton1 == singleton2) {
        printf("Both singletons are the same instance\n");
    } else {
        printf("Singletons are different instances\n");
    }
    
    free(singleton1);
    free(singleton2);
    
    return 0;
}