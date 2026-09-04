#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern in C
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    printf("Singleton1 value: %d\n", singleton1->value);
    printf("Singleton2 value: %d\n", singleton2->value);

    if (singleton1 == singleton2) {
        printf("Both pointers point to the same instance\n");
    } else {
        printf("Both pointers point to different instances\n");
    }

    free(singleton1);
    free(singleton2);

    return 0;
}