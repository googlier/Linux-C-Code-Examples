#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static void* instance[MAX_INSTANCES] = {NULL};

void* SingletonGetInstance(void* (*constructor)()) {
    if (instance_count < MAX_INSTANCES && instance[instance_count] == NULL) {
        instance[instance_count++] = constructor();
    }
    return instance[0];
}

void DestroySingletonInstance(void* (*destructor)()) {
    if (instance_count > 0) {
        destructor(instance[0]);
        instance_count--;
    }
}

// Singleton Class
typedef struct {
    int data;
} SingletonClass;

SingletonClass* CreateSingletonClass() {
    SingletonClass* obj = (SingletonClass*)malloc(sizeof(SingletonClass));
    obj->data = 42;
    return obj;
}

void DestroySingletonClass(SingletonClass* obj) {
    free(obj);
}

// Usage
int main() {
    SingletonClass* singleton = (SingletonClass*)SingletonGetInstance(CreateSingletonClass);
    printf("Singleton Data: %d\n", singleton->data);

    DestroySingletonInstance(DestroySingletonClass);
    return 0;
}