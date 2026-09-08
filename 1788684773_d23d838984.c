#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    int i;

    for(i = 0; i < MAX_INSTANCES; i++) {
        if(instance[i] == NULL) {
            instance[i] = (Singleton*)malloc(sizeof(Singleton));
            instance[i]->data = rand() % 100;
            break;
        }
    }

    return instance[i];
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Data from Singleton: %d\n", singleton->data);
    return 0;
}