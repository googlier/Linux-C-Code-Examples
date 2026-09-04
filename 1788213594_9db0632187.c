#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand();
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();
    
    printf("Instance 1 data: %d\n", instance1->data);
    printf("Instance 2 data: %d\n", instance2->data);
    
    return 0;
}