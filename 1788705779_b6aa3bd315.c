#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

// Singleton Design Pattern
typedef struct {
    char data[MAX_LENGTH];
    int length;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setData(Singleton* instance, const char* data) {
    if (strlen(data) < MAX_LENGTH) {
        strcpy(instance->data, data);
        instance->length = strlen(data);
    }
}

void printData(Singleton* instance) {
    printf("Data: %s\nLength: %d\n", instance->data, instance->length);
}

int main() {
    srand(time(0));
    int randomLength = rand() % MAX_LENGTH + 1;
    char* randomData = (char*)malloc(randomLength);
    for (int i = 0; i < randomLength - 1; i++) {
        randomData[i] = 'A' + rand() % 26;
    }
    randomData[randomLength - 1] = '\0';

    Singleton* instance = getInstance();
    setData(instance, randomData);
    printData(instance);

    free(randomData);
    return 0;
}