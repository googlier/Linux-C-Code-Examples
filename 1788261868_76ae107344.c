#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance[MAX_INSTANCES] = {NULL};

Singleton* getSingletonInstance(int data) {
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = data;
    }
    return instance[0];
}

// Factory Pattern
typedef enum {
    INSTANCE_A,
    INSTANCE_B
} InstanceType;

typedef struct {
    void (*doSomething)();
} Instance;

Instance* createInstance(InstanceType type) {
    Instance* instance = (Instance*)malloc(sizeof(Instance));
    switch (type) {
        case INSTANCE_A:
            instance->doSomething = (void (*)())printf;
            break;
        case INSTANCE_B:
            instance->doSomething = (void (*)())puts;
            break;
        default:
            instance->doSomething = NULL;
            break;
    }
    return instance;
}

void useInstance(Instance* instance, char* message) {
    instance->doSomething(message);
}

int main() {
    srand(time(NULL));

    int data = rand() % 100;
    Singleton* singleton = getSingletonInstance(data);
    printf("Singleton data: %d\n", singleton->data);

    InstanceType type = rand() % 2;
    Instance* instance = createInstance(type);
    useInstance(instance, "Hello from Instance A/B");

    return 0;
}