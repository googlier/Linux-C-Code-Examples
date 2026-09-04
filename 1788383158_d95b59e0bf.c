#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define INSTANCE_ID 0

static struct Singleton* instance[MAX_INSTANCES] = {NULL};

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance[INSTANCE_ID] == NULL) {
        instance[INSTANCE_ID] = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance[INSTANCE_ID] == NULL) {
            return NULL;
        }
        instance[INSTANCE_ID]->data = rand() % 100;
    }
    return instance[INSTANCE_ID];
}

void freeInstance() {
    if (instance[INSTANCE_ID] != NULL) {
        free(instance[INSTANCE_ID]);
        instance[INSTANCE_ID] = NULL;
    }
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton1 = getInstance();
    printf("Singleton1 data: %d\n", singleton1->data);

    struct Singleton* singleton2 = getInstance();
    printf("Singleton2 data: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Singletons are the same instance\n");
    } else {
        printf("Singletons are different instances\n");
    }

    freeInstance();

    return 0;
}