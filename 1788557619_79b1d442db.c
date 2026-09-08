#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 100

// Singleton Design Pattern
typedef struct {
    char* data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = (char*)malloc(MAX_STRING_LENGTH * sizeof(char));
        instance.count = 0;
        initialized = 1;
    }

    return &instance;
}

void appendData(char* newData) {
    Singleton* instance = getInstance();
    strcpy(instance->data + instance->count * MAX_STRING_LENGTH, newData);
    instance->count++;
}

void displayData() {
    Singleton* instance = getInstance();
    printf("Data: %s\n", instance->data);
}

int main() {
    srand(time(NULL));

    appendData("Hello ");
    appendData("World ");
    appendData("from ");
    appendData("Linux ");
    appendData("C!");

    displayData();

    return 0;
}