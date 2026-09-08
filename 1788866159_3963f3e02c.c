#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Singleton Design Pattern
typedef struct {
    int count;
    char data[MAX_LEN];
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, ""};
    return &instance;
}

void setData(Singleton* instance, char* newData) {
    strncpy(instance->data, newData, MAX_LEN);
    instance->count++;
}

char* getData(Singleton* instance) {
    return instance->data;
}

int getCount(Singleton* instance) {
    return instance->count;
}

int main() {
    Singleton* singleton = getInstance();
    setData(singleton, "Hello, World!");
    printf("Data: %s\n", getData(singleton));
    printf("Count: %d\n", getCount(singleton));
    return 0;
}