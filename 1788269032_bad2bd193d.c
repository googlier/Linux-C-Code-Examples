#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES] = {0};
    int instance_id = rand() % MAX_INSTANCES;
    if (instance[instance_id].instance_count == 0) {
        instance[instance_id].data = rand() % 100;
        instance[instance_id].instance_count = 1;
    }
    return &instance[instance_id];
}

void printData() {
    Singleton* instance = getInstance();
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));
    printData();
    printData();
    return 0;
}