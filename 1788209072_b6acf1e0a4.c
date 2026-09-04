#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance[MAX_INSTANCE] = { NULL };
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        if (instance[0] != NULL) {
            instance[0]->data = rand() % 100;
        }
    }
    return instance[0];
}

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    printf("Random Data: %d\n", singleton->data);
    return 0;
}