#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton1 = SingletonGetInstance();
    Singleton* singleton2 = SingletonGetInstance();

    if (singleton1 == singleton2) {
        printf("Singleton pattern works! Both pointers point to the same instance.\n");
        printf("Singleton value: %d\n", singleton1->value);
    } else {
        printf("Singleton pattern failed! Pointers point to different instances.\n");
    }

    free(singleton1);
    free(singleton2);

    return 0;
}