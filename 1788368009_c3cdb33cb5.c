#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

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
    return instance;
}

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

int getInstanceCount(Singleton* instance) {
    return instance->instance_count;
}

// Problem: Generate a random number and ensure it's unique in each program execution

int generateUniqueRandomNumber(int seed) {
    srand(seed);
    return rand();
}

int main() {
    int seed = time(NULL);
    Singleton* instance = getInstance();
    int random_number = generateUniqueRandomNumber(seed);
    setData(instance, random_number);
    printf("Generated unique random number: %d\n", getData(instance));
    printf("Instance count: %d\n", getInstanceCount(instance));
    return 0;
}