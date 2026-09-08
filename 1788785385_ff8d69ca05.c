#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES] = {0};
    static int count = 0;
    if (count < MAX_INSTANCES) {
        count++;
        instance[0].value = rand() % 100;
        return &instance[0];
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    if (instance != NULL) {
        printf("Singleton value: %d\n", instance->value);
    } else {
        printf("Failed to get instance\n");
    }
    return 0;
}