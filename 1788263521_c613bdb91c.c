#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* Singleton_GetInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

void Singleton_DisplayData() {
    Singleton* instance = Singleton_GetInstance();
    printf("Singleton Data: %d\n", instance->data);
}

int main() {
    Singleton_DisplayData();
    return 0;
}