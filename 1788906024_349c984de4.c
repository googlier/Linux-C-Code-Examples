#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static void* instance = NULL;

void* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance = malloc(sizeof(int));
        *instance = rand() % 100;
        instance_count++;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count--;
    }
}

// Singleton Pattern End

void* createObject(int type) {
    switch (type) {
        case 1:
            return getInstance();
        default:
            return NULL;
    }
}

void deleteObject(void* obj) {
    if (obj == getInstance()) {
        freeInstance();
    }
}

int main() {
    srand(time(NULL));

    int type = rand() % 2 + 1;
    void* obj = createObject(type);

    if (obj != NULL) {
        printf("Object created: %d\n", *(int*)obj);
        deleteObject(obj);
    } else {
        printf("Object creation failed\n");
    }

    return 0;
}