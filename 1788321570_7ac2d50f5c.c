#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern

#define MAX_STR_LEN 100

typedef struct Singleton {
    char* str;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.str = (char*)malloc(MAX_STR_LEN * sizeof(char));
        strcpy(instance.str, "Hello, World!");
    }
    return instance.instance;
}

int main() {
    Singleton* singleton = getInstance();
    printf("%s\n", singleton->str);
    free(singleton->str);
    return 0;
}