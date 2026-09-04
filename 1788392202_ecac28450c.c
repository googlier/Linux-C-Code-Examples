#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

static Singleton *instance = NULL;
static int instance_count = 0;

Singleton* get_instance(int data) {
    if (instance_count < MAX_INSTANCE) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
        }
        instance->data = data;
        instance_count++;
    }
    return instance;
}

void free_instance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton* singleton = get_instance(data);
    printf("Singleton data: %d\n", singleton->data);
    free_instance();
    return 0;
}