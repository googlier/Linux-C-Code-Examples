#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    static int instance_count = 0;
    if (singleton_instance == NULL && instance_count < MAX_INSTANCES) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->value = rand() % 100;
        instance_count++;
    }
    return singleton_instance;
}

void display_singleton_value() {
    Singleton* instance = get_singleton_instance();
    if (instance != NULL) {
        printf("Singleton value: %d\n", instance->value);
    } else {
        printf("Singleton instance not created.\n");
    }
}

int main() {
    srand(time(0));
    display_singleton_value();
    return 0;
}