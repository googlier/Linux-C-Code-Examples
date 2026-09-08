#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int value;
    struct Singleton *instance;
} singleton;

struct Singleton* getInstance() {
    if(singleton.instance == NULL) {
        singleton.instance = malloc(sizeof(struct Singleton));
        singleton.value = rand() % 100;
    }
    return singleton.instance;
}

void destroyInstance() {
    free(singleton.instance);
    singleton.instance = NULL;
}

int main() {
    srand(time(NULL));

    struct Singleton *instance1 = getInstance();
    printf("Instance 1 value: %d\n", instance1->value);

    struct Singleton *instance2 = getInstance();
    printf("Instance 2 value: %d\n", instance2->value);

    if(instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Instances are different\n");
    }

    destroyInstance();

    struct Singleton *instance3 = getInstance();
    printf("Instance 3 value: %d\n", instance3->value);

    if(instance1 == instance3) {
        printf("Instance 3 is the same as Instance 1\n");
    } else {
        printf("Instance 3 is different from Instance 1\n");
    }

    return 0;
}