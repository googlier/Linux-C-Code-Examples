#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Singleton Design Pattern
typedef struct {
    char data[MAX_LEN];
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setData(Singleton* instance, const char* newData) {
    strcpy(instance->data, newData);
}

char* getData(Singleton* instance) {
    return instance->data;
}

int main() {
    Singleton* singleton = getInstance();
    setData(singleton, "Hello, World!");
    printf("%s\n", getData(singleton));
    return 0;
}