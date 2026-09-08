#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_OBJECTS 10

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_OBJECTS];
    static int count = 0;
    if (count < MAX_OBJECTS) {
        instances[count].value = rand() % 100;
        return &instances[count++];
    } else {
        return NULL;
    }
}

// Strategy Pattern Implementation
typedef struct {
    void (*operation)();
} Strategy;

void operationA() {
    printf("Executing operation A\n");
}

void operationB() {
    printf("Executing operation B\n");
}

Strategy strategies[] = { {operationA}, {operationB} };

void executeStrategy(int choice) {
    if (choice >= 0 && choice < 2) {
        strategies[choice].operation();
    } else {
        printf("Invalid choice\n");
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton value: %d\n", singleton->value);
    } else {
        printf("Failed to create singleton instance\n");
    }

    executeStrategy(rand() % 2);

    return 0;
}