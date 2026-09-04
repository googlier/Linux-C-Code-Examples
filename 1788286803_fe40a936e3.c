#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
    struct Singleton* next;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instances[MAX_INSTANCES] = {NULL};
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count] = (Singleton*)malloc(sizeof(Singleton));
        instances[count]->data = data;
        instances[count]->next = NULL;
        count++;
        return instances[0];
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton* instance = getInstance(data);
    if (instance) {
        printf("Singleton instance data: %d\n", instance->data);
    } else {
        printf("Failed to create Singleton instance\n");
    }
    return 0;
}