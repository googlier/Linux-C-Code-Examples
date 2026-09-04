#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* getInstance()

typedef struct {
    int data;
    INSTANCE;
} Singleton;

INSTANCE {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();
    printf("Data in s1: %d\n", s1->data);
    printf("Data in s2: %d\n", s2->data);
    printf("s1 == s2: %s\n", (s1 == s2) ? "true" : "false");
    free(s1);
    return 0;
}