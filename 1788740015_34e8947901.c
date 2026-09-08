#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100

// Singleton Design Pattern
typedef struct {
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.count = 0;
        firstTime = 0;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    char* (*create)(int);
} Creator;

char* createString(int length) {
    char* str = (char*)malloc(length + 1);
    for (int i = 0; i < length; i++) {
        str[i] = 'A' + rand() % 26;
    }
    str[length] = '\0';
    return str;
}

Creator* createCreator() {
    Creator* creator = (Creator*)malloc(sizeof(Creator));
    creator->create = createString;
    return creator;
}

int main() {
    Singleton* singleton = getInstance();
    singleton->count++;

    Creator* creator = createCreator();
    char* randomString = creator->create(10);
    printf("Random String: %s\n", randomString);
    printf("Singleton Count: %d\n", singleton->count);

    free(randomString);
    free(creator);

    return 0;
}