#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance.data = rand() % 100;
        instance_count++;
        return &instance;
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    if (instance != NULL) {
        printf("Singleton instance data: %d\n", instance->data);
    } else {
        printf("Failed to create singleton instance\n");
    }

    return 0;
}