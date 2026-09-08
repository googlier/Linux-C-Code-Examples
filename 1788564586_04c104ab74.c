#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance[MAX_INSTANCES] = {NULL};
static int instance_count = 0;

Singleton* getSingletonInstance(int data) {
    if (instance_count < MAX_INSTANCES) {
        if (instance[instance_count] == NULL) {
            instance[instance_count] = (Singleton*)malloc(sizeof(Singleton));
            instance[instance_count]->data = data;
            instance_count++;
        }
    }
    return instance[0];
}

void freeSingletonInstance() {
    for (int i = 0; i < instance_count; i++) {
        free(instance[i]);
    }
    instance_count = 0;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    Singleton* singleton = getSingletonInstance(randomData);
    printf("Singleton Data: %d\n", singleton->data);

    freeSingletonInstance();

    return 0;
}