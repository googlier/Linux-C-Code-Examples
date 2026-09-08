#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
    struct Singleton *instance[MAX_INSTANCES];
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    int index = 0;
    while (instance[index] != NULL) {
        if (instance[index]->data == data) {
            return instance[index];
        }
        index++;
        if (index == MAX_INSTANCES) {
            return NULL;
        }
    }
    instance[index] = (Singleton*)malloc(sizeof(Singleton));
    instance[index]->data = data;
    instance[index]->instance[index] = instance[index];
    return instance[index];
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton* singleton = getInstance(randomData);
    printf("Random Data: %d\n", randomData);
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}