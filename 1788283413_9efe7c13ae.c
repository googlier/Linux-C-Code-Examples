#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

int main() {
    Singleton* instance = getInstance();
    printf("Singleton data: %d\n", instance->data);
    return 0;
}