#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

static Singleton* instance[MAX_INSTANCES] = { NULL };

Singleton* getInstance() {
    static int instance_count = 0;
    if (instance_count >= MAX_INSTANCES) return NULL;
    if (instance[instance_count] == NULL) {
        instance[instance_count] = (Singleton*)malloc(sizeof(Singleton));
        instance[instance_count]->value = rand() % 100;
    }
    return instance[instance_count++];
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Random value in singleton: %d\n", singleton->value);
    } else {
        printf("Failed to get instance\n");
    }
    return 0;
}