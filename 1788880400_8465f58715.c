#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getSingletonInstance(int data) {
    if (instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance_count++;
    } else {
        printf("Instance limit reached\n");
    }
    return instance;
}

void setSingletonData(Singleton* instance, int data) {
    if (instance) {
        instance->data = data;
    }
}

int getSingletonData(Singleton* instance) {
    if (instance) {
        return instance->data;
    }
    return -1;
}

void freeSingletonInstance() {
    if (instance) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(NULL));
    int random_data = rand() % 100;

    Singleton* singleton = getSingletonInstance(random_data);
    if (singleton) {
        printf("Singleton Data: %d\n", getSingletonData(singleton));

        setSingletonData(singleton, random_data + 10);
        printf("Updated Singleton Data: %d\n", getSingletonData(singleton));
    }

    freeSingletonInstance();
    return 0;
}