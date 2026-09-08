#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE struct Singleton* getInstance()
INSTANCE
#define INSTANCE_VAR static struct Singleton* instance = NULL;
INSTANCE_VAR

struct Singleton {
    int data;
    INSTANCE
};

INSTANCE {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    INSTANCE instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);
    INSTANCE anotherInstance = getInstance();
    printf("Another Singleton Data: %d\n", anotherInstance->data);
    return 0;
}