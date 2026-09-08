#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

static Singleton* instance[MAX_INSTANCES] = {NULL};

Singleton* getInstance() {
    static int count = 0;
    if (count < MAX_INSTANCES) {
        if (instance[count] == NULL) {
            instance[count] = (Singleton*)malloc(sizeof(Singleton));
            instance[count]->value = rand() % 100;
        }
        count++;
        return instance[0];
    }
    return NULL;
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Random Number: %d\n", singleton->value);
    } else {
        printf("Singleton instance already created\n");
    }
    return 0;
}