#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    printf("Singleton1 data: %d\n", singleton1->data);
    printf("Singleton2 data: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both singletons point to the same instance\n");
    } else {
        printf("Error: Singletons do not point to the same instance\n");
    }

    free(singleton1);

    return 0;
}