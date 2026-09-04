#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void setValue(int val) {
    getInstance()->value = val;
}

int getValue() {
    return getInstance()->value;
}

int main() {
    srand(time(NULL));

    struct Singleton *s1 = getInstance();
    printf("Initial value: %d\n", getValue());

    setValue(42);
    struct Singleton *s2 = getInstance();
    printf("Updated value: %d\n", getValue());

    if (s1 == s2) {
        printf("Both pointers point to the same instance.\n");
    }

    free(s1);
    return 0;
}