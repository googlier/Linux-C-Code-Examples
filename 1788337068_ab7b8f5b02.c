#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static struct Singleton* instance[MAX_INSTANCES] = {NULL};

struct Singleton {
    int data;
    struct Singleton* (*getInstance)();
    void (*setData)(int);
    int (*getData)();
};

struct Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance[instance_count] = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance_count++;
    }
    return instance[0];
}

void setData(int data) {
    instance[0]->data = data;
}

int getData() {
    return instance[0]->data;
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    int random_data = rand() % 100;

    setData(random_data);
    printf("Data set: %d\n", getData());

    return 0;
}