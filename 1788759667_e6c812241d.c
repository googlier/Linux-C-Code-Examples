#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance_count = 0;
    }
    instance->instance_count++;
    if (instance->instance_count > MAX_INSTANCES) {
        free(instance);
        instance = NULL;
    }
    return instance;
}

void setData(Singleton* instance, int value) {
    instance->data = value;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Problem: Implement a program that generates a random number and uses a Singleton pattern to store and retrieve this number

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;

    Singleton* instance = getInstance();
    setData(instance, random_number);

    printf("Random Number: %d\n", getData(instance));

    return 0;
}