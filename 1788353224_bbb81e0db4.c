#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_BUFFER_SIZE 1024

typedef struct {
    char buffer[MAX_BUFFER_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void writeData(Singleton* instance, const char* data) {
    if (instance->count + strlen(data) < MAX_BUFFER_SIZE) {
        strcpy(instance->buffer + instance->count, data);
        instance->count += strlen(data);
    }
}

void readData(Singleton* instance) {
    if (instance->count > 0) {
        printf("Data: %s\n", instance->buffer);
    } else {
        printf("No data available.\n");
    }
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();

    char buffer[20];
    int i;
    for (i = 0; i < 5; i++) {
        sprintf(buffer, "Data %d\n", i);
        writeData(singleton, buffer);
    }

    readData(singleton);

    return 0;
}