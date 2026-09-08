#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int ref_count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int created = 0;

    if (!instance && created < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->ref_count = 1;
        created++;
    } else {
        instance->ref_count++;
    }

    return instance;
}

void releaseInstance() {
    static Singleton* instance = NULL;
    if (instance) {
        instance->ref_count--;
        if (instance->ref_count == 0) {
            free(instance);
            instance = NULL;
        }
    }
}

int main() {
    srand(time(0));

    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();
    printf("Singleton 1 data: %d\n", s1->data);
    printf("Singleton 2 data: %d\n", s2->data);

    releaseInstance();
    releaseInstance();

    return 0;
}