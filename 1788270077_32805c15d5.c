#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

// Singleton Pattern
static char* instance = NULL;

char* getInstance() {
    if(instance == NULL) {
        instance = (char*)malloc(MAX_STR_LEN * sizeof(char));
        strcpy(instance, "Hello, World!");
    }
    return instance;
}

void freeInstance() {
    if(instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    char* str = getInstance();
    printf("%s\n", str);
    freeInstance();
    return 0;
}