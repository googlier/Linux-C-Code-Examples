#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCE];
    static int initialized = 0;

    if (!initialized) {
        for (int i = 0; i < MAX_INSTANCE; i++) {
            instance[i].data = rand();
        }
        initialized = 1;
    }

    return &instance[0];
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Random Data: %d\n", instance->data);

    return 0;
}