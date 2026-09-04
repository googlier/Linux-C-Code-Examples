#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static struct Singleton* instances[MAX_INSTANCES] = {NULL};

struct Singleton {
    int data;
};

struct Singleton* getSingleton() {
    if (instance_count < MAX_INSTANCES) {
        instances[instance_count] = (struct Singleton*)malloc(sizeof(struct Singleton));
        instances[instance_count]->data = rand();
        instance_count++;
    }
    return instances[0];
}

int main() {
    srand(time(NULL));
    struct Singleton* instance = getSingleton();
    printf("Singleton data: %d\n", instance->data);
    return 0;
}