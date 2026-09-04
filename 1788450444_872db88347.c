#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getSingleton() {
    if (instance == NULL) {
        if (instance_count >= MAX_INSTANCES) {
            printf("Cannot create more instances\n");
            return NULL;
        }
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance_count++;
    }
    return instance;
}

void freeSingleton() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(NULL));
    Singleton* s1 = getSingleton();
    Singleton* s2 = getSingleton();

    if (s1 == s2) {
        printf("Singleton pattern implemented correctly\n");
        printf("Data in singleton instance: %d\n", s1->data);
    } else {
        printf("Singleton pattern not implemented correctly\n");
    }

    freeSingleton();
    return 0;
}