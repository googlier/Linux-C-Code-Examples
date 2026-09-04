#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instance.data = rand() % 100;
        count++;
        return &instance;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton data: %d\n", singleton->data);
    } else {
        printf("Singleton instance already exists\n");
    }

    return 0;
}