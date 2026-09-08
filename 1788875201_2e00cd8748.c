#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char *value;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = (char*)malloc(MAX_STRING_LENGTH * sizeof(char));
        strcpy(instance->value, "Instance created");
    }
    return instance;
}

void freeInstance(Singleton *instance) {
    if (instance != NULL) {
        free(instance->value);
        free(instance);
    }
}

int main() {
    Singleton *instance1 = getInstance();
    Singleton *instance2 = getInstance();
    
    if (strcmp(instance1->value, instance2->value) == 0) {
        printf("Singleton pattern works: both instances have the same value\n");
    } else {
        printf("Singleton pattern does not work: instances have different values\n");
    }

    freeInstance(instance1);
    freeInstance(instance2);

    return 0;
}