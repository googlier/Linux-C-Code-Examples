#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getSingletonInstance(int data) {
    if (instance_count >= MAX_INSTANCE) {
        printf("Instance limit reached\n");
        return NULL;
    }
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            return NULL;
        }
        instance->data = data;
        instance_count++;
    }
    return instance;
}

void freeSingletonInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton* singleton = getSingletonInstance(data);
    if (singleton != NULL) {
        printf("Singleton instance data: %d\n", singleton->data);
    }
    freeSingletonInstance();
    return 0;
}