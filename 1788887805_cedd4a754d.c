#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* get_singleton() {
    static Singleton instance;
    instance.instance_count++;
    if (instance.instance_count > MAX_INSTANCES) {
        fprintf(stderr, "Cannot create more than %d instances of Singleton\n", MAX_INSTANCES);
        exit(1);
    }
    instance.value = rand() % 100;
    return &instance;
}

void use_singleton() {
    Singleton* singleton = get_singleton();
    printf("Singleton Value: %d\n", singleton->value);
}

int main() {
    srand(time(0));
    use_singleton();
    return 0;
}