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
        fprintf(stderr, "Cannot create more than %d instances of Singleton\n", MAX_INSTANCES);
        exit(1);
    }
    return &instance;
}

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;

    Singleton* singleton = getInstance();
    setData(singleton, random_value);

    printf("Random Value: %d\n", getData(singleton));

    return 0;
}