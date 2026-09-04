#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    static int created = 0;

    if (!created) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance->data = 0;
        created = 1;
    }

    return instance;
}

// Problem: Generate a random number between 1 and 100 and increment it each time getInstance is called

int main() {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        Singleton* singleton = getInstance();
        singleton->data += rand() % 100 + 1;
        printf("Instance Data: %d\n", singleton->data);
    }

    return 0;
}