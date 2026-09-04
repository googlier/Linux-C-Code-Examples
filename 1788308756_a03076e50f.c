#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instanceCount;
    int* data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instanceCount = 0;
        instance->data = (int*)malloc(sizeof(int) * 10);
        srand(time(NULL));
        for (int i = 0; i < 10; i++) {
            instance->data[i] = rand() % 100;
        }
        if (++instance->instanceCount > MAX_INSTANCES) {
            instance->instanceCount--;
            free(instance);
            instance = NULL;
        }
    }
    return instance;
}

void displayData() {
    Singleton* instance = getInstance();
    if (instance != NULL) {
        printf("Data: ");
        for (int i = 0; i < 10; i++) {
            printf("%d ", instance->data[i]);
        }
        printf("\n");
    }
}

int main() {
    displayData();
    return 0;
}