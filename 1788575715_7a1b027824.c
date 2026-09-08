#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define INSTANCE_ID 0

typedef struct {
    int id;
    char *data;
} Singleton;

Singleton *instance = NULL;
int instance_count = 0;

Singleton* getInstance(const char *data) {
    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->id = INSTANCE_ID;
        instance->data = (char *)malloc((strlen(data) + 1) * sizeof(char));
        strcpy(instance->data, data);
        instance_count++;
    }
    return instance;
}

void releaseInstance() {
    if (instance != NULL) {
        free(instance->data);
        free(instance);
        instance = NULL;
        instance_count--;
    }
}

void printData() {
    if (instance != NULL) {
        printf("Data: %s\n", instance->data);
    } else {
        printf("No instance available.\n");
    }
}

int main() {
    getInstance("Hello, Singleton!");
    printData();
    releaseInstance();
    printData();
    return 0;
}