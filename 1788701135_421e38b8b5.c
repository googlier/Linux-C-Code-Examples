#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define INSTANCE_ID 0

typedef struct {
    int id;
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance[INSTANCE_ID].id = INSTANCE_ID;
        instance[INSTANCE_ID].data = rand() % 100;
        count++;
    }
    return &instance[INSTANCE_ID];
}

int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    printf("Singleton Instance ID: %d, Data: %d\n", singletonInstance->id, singletonInstance->data);
    return 0;
}