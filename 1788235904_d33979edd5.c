#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* instance = NULL;
int count = 0;

Singleton* getInstance(int data) {
    if (instance == NULL) {
        if (count < MAX_INSTANCES) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = data;
            count++;
        } else {
            printf("Maximum instances reached\n");
            return NULL;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        count = 0;
    }
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    Singleton* mySingleton = getInstance(randomData);
    if (mySingleton != NULL) {
        printf("Singleton data: %d\n", mySingleton->data);
    }

    freeInstance();

    return 0;
}