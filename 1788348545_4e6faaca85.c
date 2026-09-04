#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instances[MAX_INSTANCES] = {NULL};
static int instance_count = 0;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        if (instances[instance_count] == NULL) {
            instances[instance_count] = (Singleton*)malloc(sizeof(Singleton));
            instances[instance_count]->data = rand() % 100;
        }
        instance_count++;
        return instances[instance_count - 1];
    }
    return NULL;
}

void destroyInstance(Singleton* instance) {
    for (int i = 0; i < instance_count; i++) {
        if (instances[i] == instance) {
            free(instances[i]);
            instances[i] = NULL;
            while (i < instance_count - 1) {
                instances[i] = instances[i + 1];
                i++;
            }
            instance_count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    if (instance != NULL) {
        printf("Data in Singleton instance: %d\n", instance->data);
        destroyInstance(instance);
    } else {
        printf("Cannot create more instances of Singleton\n");
    }
    return 0;
}