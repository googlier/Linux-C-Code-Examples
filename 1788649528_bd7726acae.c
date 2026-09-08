#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int instance_count;
} Singleton;

Singleton* get_singleton_instance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.instance_count++;
        return &instance;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;
    Singleton* singleton = get_singleton_instance();
    if (singleton != NULL) {
        singleton->data = random_number;
        printf("Random number generated: %d\n", singleton->data);
    } else {
        printf("Singleton instance limit reached\n");
    }
    return 0;
}