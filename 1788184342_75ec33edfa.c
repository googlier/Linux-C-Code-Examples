#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_INSTANCE 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance_count = 0;
    } else {
        instance->instance_count++;
    }
    return instance;
}

int main() {
    srand(time(0));
    int num = rand() % MAX_INSTANCE;

    if (num == 0) {
        Singleton* instance = getInstance();
        instance->data++;
        printf("Singleton instance data: %d\n", instance->data);
    } else {
        printf("No instance created\n");
    }

    return 0;
}