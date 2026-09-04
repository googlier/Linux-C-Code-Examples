#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int *instance = NULL;

int *getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = 42;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    void (*create)();
} Factory;

void createInteger() {
    printf("Integer created\n");
}

Factory factory = {createInteger};

// Observer Pattern
typedef struct {
    void (*update)();
} Observer;

void updateDisplay(int *value) {
    printf("Display updated with value: %d\n", *value);
}

Observer observer = {updateDisplay};

int main() {
    srand(time(0));
    int choice = rand() % 3;

    switch (choice) {
        case 0:
            printf("Singleton Pattern\n");
            printf("Instance value: %d\n", *getInstance());
            break;
        case 1:
            printf("Factory Pattern\n");
            factory.create();
            break;
        case 2:
            printf("Observer Pattern\n");
            int value = 100;
            observer.update(&value);
            break;
    }

    return 0;
}