#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = 0;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    setData(42);
    printf("Data: %d\n", getData());
    freeInstance();
    return 0;
}