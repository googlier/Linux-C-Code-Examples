#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define MAX_INSTANCE_NAME_LEN 10

typedef struct Singleton {
    char name[MAX_INSTANCE_NAME_LEN];
    int data;
} Singleton;

Singleton* instance[MAX_INSTANCES] = {NULL};

Singleton* getSingletonInstance(const char* name, int data) {
    for(int i = 0; i < MAX_INSTANCES; i++) {
        if(instance[i] == NULL) {
            instance[i] = (Singleton*)malloc(sizeof(Singleton));
            strncpy(instance[i]->name, name, MAX_INSTANCE_NAME_LEN);
            instance[i]->data = data;
            return instance[i];
        } else if(strcmp(instance[i]->name, name) == 0) {
            return instance[i];
        }
    }
    return NULL;
}

void freeSingletonInstance(const char* name) {
    for(int i = 0; i < MAX_INSTANCES; i++) {
        if(instance[i] != NULL && strcmp(instance[i]->name, name) == 0) {
            free(instance[i]);
            instance[i] = NULL;
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;
    const char* name = "RandomInstance";
    Singleton* singleton = getSingletonInstance(name, num);
    if(singleton != NULL) {
        printf("Singleton instance created with name %s and data %d\n", singleton->name, singleton->data);
    } else {
        printf("Failed to create singleton instance\n");
    }
    freeSingletonInstance(name);
    return 0;
}