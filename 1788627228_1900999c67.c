#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Function to simulate a task that uses the Singleton
void performTask() {
    struct Singleton* s = getInstance();
    if (s != NULL) {
        printf("Task performed with data: %d\n", s->data);
    } else {
        printf("Failed to get Singleton instance\n");
    }
}

int main() {
    srand(time(NULL));

    performTask();
    performTask();

    freeInstance();

    return 0;
}