```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_BUFFER_SIZE 1024

typedef struct {
    char buffer[MAX_BUFFER_SIZE];
    size_t size;
    int initialized;
} Singleton;

Singleton* getSingleton() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->size = 0;
        instance->initialized = 0;
    }
    return instance;
}

void addToBuffer(const char* str) {
    Singleton* singleton = getSingleton();
    if (!singleton->initialized) {
        strcpy(singleton->buffer, str);
        singleton->size = strlen(str);
        singleton->initialized = 1;
    } else {
        if (strlen(singleton->buffer) + strlen(str) < MAX_BUFFER_SIZE) {
            strcat(singleton->buffer, str);
            singleton->size += strlen(str);
        }
    }
}

void printBuffer() {
    Singleton* singleton = getSingleton();
    if (singleton->initialized) {
        printf("Buffer Content: %s\n", singleton->buffer);
    } else {
        printf("Buffer is empty.\n");
    }
}

int main() {
    srand(time(NULL));

    addToBuffer("Hello, ");
    addToBuffer("world!");
    printBuffer();

    addToBuffer(" This is a test.");
    printBuffer();

    return 0;
}
```