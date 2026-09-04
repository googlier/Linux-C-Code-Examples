#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();
    
    if (instance1 == instance2) {
        printf("Singleton pattern works: Data = %d\n", instance1->data);
    } else {
        printf("Singleton pattern failed\n");
    }
    
    return 0;
}