#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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
    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);
    return 0;
}