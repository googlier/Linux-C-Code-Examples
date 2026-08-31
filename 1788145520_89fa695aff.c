#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
    int *data;
} SingletonInstance;

SingletonInstance *instances[MAX_INSTANCES] = {NULL};

SingletonInstance* getInstance(int id) {
    for (int i = 0; i < MAX_INSTANCES; i++) {
        if (instances[i] != NULL && instances[i]->id == id) {
            return instances[i];
        }
    }
    if (instances[0] == NULL) {
        instances[0] = (SingletonInstance*)malloc(sizeof(SingletonInstance));
        instances[0]->id = id;
        instances[0]->data = (int*)malloc(sizeof(int));
        *instances[0]->data = rand() % 100;
        return instances[0];
    }
    return NULL;
}

void freeSingleton() {
    for (int i = 0; i < MAX_INSTANCES; i++) {
        if (instances[i] != NULL) {
            free(instances[i]->data);
            free(instances[i]);
            instances[i] = NULL;
        }
    }
}

int main() {
    srand(time(0));
    int id1 = 1;
    int id2 = 1;
    
    SingletonInstance *instance1 = getInstance(id1);
    SingletonInstance *instance2 = getInstance(id2);
    
    printf("Instance 1 data: %d\n", *instance1->data);
    printf("Instance 2 data: %d\n", *instance2->data);
    
    printf("Are both instances the same? %s\n", (instance1 == instance2) ? "Yes" : "No");
    
    freeSingleton();
    
    return 0;
}