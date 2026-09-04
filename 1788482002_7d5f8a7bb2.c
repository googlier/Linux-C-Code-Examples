#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define MAX_INSTANCES 5

typedef struct {
    int data[MAX_INSTANCES];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int initialized = 0;
    
    if (!instance) {
        if (!initialized) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->count = 0;
            initialized = 1;
        } else {
            instance->count++;
        }
    }
    
    if (instance->count >= MAX_INSTANCES) {
        printf("Too many instances!\n");
        exit(1);
    }
    
    return instance;
}

void setInstanceData(int value) {
    Singleton* instance = getInstance();
    if (instance->count == 0) {
        instance->data[instance->count++] = value;
    } else {
        printf("Instance already set!\n");
    }
}

void printInstanceData() {
    Singleton* instance = getInstance();
    if (instance->count > 0) {
        printf("Instance data: %d\n", instance->data[instance->count-1]);
    } else {
        printf("No instance data set yet!\n");
    }
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    
    setInstanceData(value);
    printInstanceData();
    
    return 0;
}