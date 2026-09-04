#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    char data[MAX_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        instance.count++;
    }
    return &instance;
}

void appendData(Singleton* singleton, const char* str) {
    int len = strlen(str);
    if (len + strlen(singleton->data) < MAX_SIZE) {
        strcat(singleton->data, str);
    }
}

void printData(Singleton* singleton) {
    printf("Data: %s\n", singleton->data);
}

int main() {
    Singleton* singleton = getInstance();
    appendData(singleton, "Hello, ");
    appendData(singleton, "world!");
    printData(singleton);
    return 0;
}