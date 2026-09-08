#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
    int instances[MAX_INSTANCES];
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->count = 0;
        instance->instances[instance->count++] = 1;
    }
    return instance;
}

void setData(int value) {
    Singleton *instance = getInstance();
    instance->data = value;
}

int getData() {
    Singleton *instance = getInstance();
    return instance->data;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    setData(value);
    printf("Random Value: %d\n", getData());
    return 0;
}