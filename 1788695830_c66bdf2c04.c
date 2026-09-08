#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int created = 0;
    if (created < MAX_INSTANCES) {
        instance.value = rand() % 100;
        created++;
        return &instance;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    if (instance != NULL) {
        printf("Singleton Value: %d\n", instance->value);
    } else {
        printf("Failed to create instance\n");
    }
    return 0;
}