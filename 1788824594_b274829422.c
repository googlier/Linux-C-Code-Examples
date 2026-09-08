#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(void);
} Creator;

void createInteger(void) {
    printf("Creating an integer\n");
}

void createString(void) {
    printf("Creating a string\n");
}

Creator* getCreator(char* type) {
    if (strcmp(type, "integer") == 0) {
        static Creator creator = {createInteger};
        return &creator;
    } else if (strcmp(type, "string") == 0) {
        static Creator creator = {createString};
        return &creator;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton value: %d\n", singletonInstance->value);

    Creator* creator = getCreator("integer");
    if (creator) {
        creator->create();
    }

    creator = getCreator("string");
    if (creator) {
        creator->create();
    }

    return 0;
}