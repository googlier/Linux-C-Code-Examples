#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static int *instance[MAX_INSTANCES];

int* getInstance(int data) {
    if (instance_count < MAX_INSTANCES) {
        instance[instance_count++] = (int*)malloc(sizeof(int));
        *instance[instance_count-1] = data;
        return instance[instance_count-1];
    }
    return NULL;
}

// Observer Design Pattern
#define MAX_OBERVERS 5
static int observers[MAX_OBERVERS];
static int observer_count = 0;

void addObserver(int observer) {
    if (observer_count < MAX_OBERVERS) {
        observers[observer_count++] = observer;
    }
}

void notifyObservers(int data) {
    for (int i = 0; i < observer_count; i++) {
        printf("Observer %d received data: %d\n", observers[i], data);
    }
}

int main() {
    srand(time(0));
    int data = rand() % 100;
    int *singletonInstance = getInstance(data);
    if (singletonInstance != NULL) {
        printf("Singleton instance created with data: %d\n", *singletonInstance);
        addObserver(*singletonInstance);
        notifyObservers(*singletonInstance);
    } else {
        printf("Failed to create singleton instance\n");
    }
    return 0;
}