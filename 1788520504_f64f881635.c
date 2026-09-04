#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.getValue == NULL) {
        instance.getValue = &getValue;
    }
    return &instance;
}

int getValue() {
    static int value = 0;
    return value++;
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;
    Singleton* singleton = getInstance();
    singleton->data = random_number;

    printf("Random number: %d\n", singleton->getValue());
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}