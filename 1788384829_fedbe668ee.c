#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    char data[100];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount].count = 0;
        instanceCount++;
        return &instances[0];
    } else {
        printf("Singleton instance limit reached\n");
        return NULL;
    }
}

// Utility function to generate random string
void generateRandomString(char* str, int length) {
    static const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < length; i++) {
        str[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    str[length] = '\0';
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    if (instance) {
        generateRandomString(instance->data, 100);
        printf("Singleton data: %s\n", instance->data);
        instance->count++;
        printf("Instance count: %d\n", instance->count);
    }
    return 0;
}