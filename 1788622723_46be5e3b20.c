#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_BUFFER_SIZE 1024

typedef struct Singleton {
    char* buffer;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.buffer = (char*)malloc(MAX_BUFFER_SIZE);
        memset(instance.buffer, 0, MAX_BUFFER_SIZE);
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

void appendText(const char* text) {
    Singleton* instance = getInstance();
    if (strlen(instance->buffer) + strlen(text) < MAX_BUFFER_SIZE) {
        strcat(instance->buffer, text);
        instance->count++;
    }
}

void printBuffer() {
    Singleton* instance = getInstance();
    printf("Buffer: %s\nCount: %d\n", instance->buffer, instance->count);
}

int main() {
    srand(time(NULL));
    int numOps = rand() % 10 + 1;
    for (int i = 0; i < numOps; i++) {
        int operation = rand() % 2;
        if (operation == 0) {
            char text[20];
            snprintf(text, sizeof(text), "Operation %d ", i + 1);
            appendText(text);
        } else {
            printBuffer();
        }
    }
    return 0;
}