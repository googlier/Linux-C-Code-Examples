#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
    struct Singleton* instance[MAX_INSTANCES];
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        for (int i = 0; i < MAX_INSTANCES; i++) {
            instance->instance[i] = NULL;
        }
    }
    return instance;
}

void setData(Singleton* instance, int data) {
    if (instance != NULL) {
        instance->data = data;
    }
}

int getData(Singleton* instance) {
    if (instance != NULL) {
        return instance->data;
    }
    return -1;
}

int main() {
    srand(time(0));
    Singleton* s = getInstance();
    printf("Initial Data: %d\n", getData(s));
    setData(s, 42);
    printf("Updated Data: %d\n", getData(s));
    return 0;
}