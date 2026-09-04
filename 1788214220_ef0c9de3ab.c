#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_MAX 10

typedef struct {
    int value;
} Singleton;

Singleton* instance[INSTANCE_MAX];
int instance_count = 0;

Singleton* getInstance(int value) {
    if (instance_count >= INSTANCE_MAX) {
        printf("Singleton instance limit reached\n");
        return NULL;
    }
    if (instance[value % INSTANCE_MAX] == NULL) {
        instance[value % INSTANCE_MAX] = (Singleton*)malloc(sizeof(Singleton));
        instance[value % INSTANCE_MAX]->value = value;
    }
    return instance[value % INSTANCE_MAX];
}

void freeInstance() {
    for (int i = 0; i < INSTANCE_MAX; i++) {
        if (instance[i] != NULL) {
            free(instance[i]);
            instance[i] = NULL;
        }
    }
    instance_count = 0;
}

// Problem: Implement a function to generate a random number between 1 and 100 and return a singleton instance of that number

int generateRandomNumber() {
    srand(time(NULL));
    return rand() % 100 + 1;
}

int main() {
    int random_number = generateRandomNumber();
    Singleton* singleton = getInstance(random_number);
    if (singleton != NULL) {
        printf("Singleton instance created for number: %d\n", singleton->value);
    } else {
        printf("Failed to create singleton instance\n");
    }

    freeInstance();
    return 0;
}