#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    int (*fetchData)();
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->fetchData = fetchData;
    }
    return instance;
}

int fetchData() {
    srand(time(NULL));
    return rand() % 100;
}

int main() {
    Singleton* instance = getInstance();
    printf("Initial data: %d\n", instance->data);
    instance->data = instance->fetchData();
    printf("Updated data: %d\n", instance->data);
    return 0;
}