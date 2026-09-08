#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

void releaseInstance() {
    Singleton* instance = getInstance(0);
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton1 = getInstance(rand() % 100);
    Singleton* singleton2 = getInstance(rand() % 100);

    printf("Data in Singleton 1: %d\n", singleton1->data);
    printf("Data in Singleton 2: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both Singletons point to the same instance\n");
    } else {
        printf("Singletons point to different instances\n");
    }

    releaseInstance();

    return 0;
}