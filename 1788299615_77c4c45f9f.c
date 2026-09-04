#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.instance_count++;
    if (instance.instance_count > MAX_INSTANCES) {
        printf("Singleton instance limit reached\n");
        exit(1);
    }
    return &instance;
}

int main() {
    srand(time(NULL));

    int num_processes = rand() % 5 + 1;

    printf("Generating %d random processes\n", num_processes);

    for (int i = 0; i < num_processes; i++) {
        Singleton* instance = getInstance();
        instance->data = rand() % 100;
        printf("Process %d: Random data = %d\n", i + 1, instance->data);
    }

    return 0;
}