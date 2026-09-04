#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Implement a Singleton pattern to create a single instance of a resource

typedef struct Resource {
    int data;
} Resource;

Resource* getInstance() {
    static Resource* instance = NULL;
    if (instance == NULL) {
        instance = (Resource*)malloc(sizeof(Resource));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Resource* res1 = getInstance();
    Resource* res2 = getInstance();
    printf("Data from instance 1: %d\n", res1->data);
    printf("Data from instance 2: %d\n", res2->data);
    if (res1 == res2) {
        printf("Both instances are the same\n");
    } else {
        printf("Instances are different\n");
    }
    return 0;
}