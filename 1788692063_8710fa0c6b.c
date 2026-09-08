#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;
int* getInstance() {
    if (instance == 0) {
        instance = 1;
        int* uniqueInstance = (int*)malloc(sizeof(int));
        *uniqueInstance = rand() % 100;
        return uniqueInstance;
    } else {
        return NULL;
    }
}

// Factory Design Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory factory = { getInstance };

int main() {
    srand(time(NULL));
    int* instance1 = factory.createInstance();
    int* instance2 = factory.createInstance();

    if (instance1 != NULL && instance2 != NULL) {
        printf("Instance 1: %d\nInstance 2: %d\n", *instance1, *instance2);
        if (*instance1 != *instance2) {
            printf("Design Pattern Working Correctly\n");
        } else {
            printf("Design Pattern Not Working Correctly\n");
        }
    } else {
        printf("Design Pattern Not Working Correctly\n");
    }

    if (instance1 != NULL) {
        free(instance1);
    }
    if (instance2 != NULL) {
        free(instance2);
    }

    return 0;
}