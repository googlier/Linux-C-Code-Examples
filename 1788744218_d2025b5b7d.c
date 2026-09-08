#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % SIZE;
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);
    return 0;
}