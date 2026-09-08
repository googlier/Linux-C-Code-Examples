#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

static Singleton* instance[MAX_INSTANCES] = { NULL };
static int count = 0;

Singleton* getInstance() {
    if (count >= MAX_INSTANCES) {
        return NULL;
    }
    if (instance[count] == NULL) {
        instance[count] = (Singleton*)malloc(sizeof(Singleton));
        instance[count]->value = rand() % 100;
    }
    count++;
    return instance[count-1];
}

void freeInstance() {
    for (int i = 0; i < count; i++) {
        if (instance[i] != NULL) {
            free(instance[i]);
            instance[i] = NULL;
        }
    }
    count = 0;
}

// Problem: Generate a random number and store it in a Singleton instance
int main() {
    srand(time(NULL));
    Singleton* mySingleton = getInstance();
    if (mySingleton != NULL) {
        printf("Random number: %d\n", mySingleton->value);
        freeInstance();
    } else {
        printf("Error: Singleton instance limit reached\n");
    }
    return 0;
}