#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct {
    int value;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.increment == NULL) {
        instance.increment = &increment;
    }
    return &instance;
}

int increment(Singleton* instance) {
    instance->value++;
    return instance->value;
}

int main() {
    srand(time(0));
    int choice = rand() % 5;

    switch (choice) {
        case 0:
            printf("Incrementing Singleton...\n");
            printf("New Value: %d\n", getInstance()->increment(getInstance()));
            break;
        case 1:
            printf("Incrementing Singleton...\n");
            printf("New Value: %d\n", getInstance()->increment(getInstance()));
            break;
        case 2:
            printf("Incrementing Singleton...\n");
            printf("New Value: %d\n", getInstance()->increment(getInstance()));
            break;
        case 3:
            printf("Incrementing Singleton...\n");
            printf("New Value: %d\n", getInstance()->increment(getInstance()));
            break;
        case 4:
            printf("Incrementing Singleton...\n");
            printf("New Value: %d\n", getInstance()->increment(getInstance()));
            break;
        default:
            printf("Invalid choice\n");
            break;
    }

    return 0;
}