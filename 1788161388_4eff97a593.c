#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON_INSTANCE(class, instance_name, ...) \
    static class* instance_name = NULL; \
    if (!instance_name) { \
        instance_name = (class*) malloc(sizeof(class)); \
        if (instance_name) { \
            class##_constructor(instance_name, ##__VA_ARGS__); \
        } \
    } \
    return instance_name

typedef struct {
    int data;
} Singleton;

void Singleton_constructor(Singleton* self, int initial_data) {
    self->data = initial_data;
}

int Singleton_getData(Singleton* self) {
    return self->data;
}

Singleton* getInstance() {
    GET_SINGLETON_INSTANCE(Singleton, singletonInstance, 42);
}

int main() {
    Singleton* instance = getInstance();
    printf("Singleton data: %d\n", Singleton_getData(instance));
    return 0;
}