#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int created = 0;

    if (created < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->count = 1;
        created++;
    } else {
        instance->count++;
    }

    return instance;
}

int main() {
    srand(time(NULL));

    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    printf("Singleton 1 Data: %d\n", singleton1->data);
    printf("Singleton 1 Count: %d\n", singleton1->count);
    printf("Singleton 2 Data: %d\n", singleton2->data);
    printf("Singleton 2 Count: %d\n", singleton2->count);

    if (singleton1 == singleton2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }

    return 0;
}