#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
#define SingletonInstance(type, name) \
static type *name = NULL; \
type *getInstance() { \
    if (name == NULL) { \
        name = (type *)malloc(sizeof(type)); \
        if (name == NULL) { \
            fprintf(stderr, "Memory allocation failed\n"); \
            exit(EXIT_FAILURE); \
        } \
        memset(name, 0, sizeof(type)); \
    } \
    return name; \
}

typedef struct {
    int value;
} Logger;

SingletonInstance(Logger, loggerInstance)

void logValue(int value) {
    loggerInstance->value = value;
    printf("Value logged: %d\n", value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % MAX;
    logValue(randomValue);
    return 0;
}