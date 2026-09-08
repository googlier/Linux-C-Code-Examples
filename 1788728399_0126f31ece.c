#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance(int* instanceCount) {
    static Singleton* instance = NULL;
    if (*instanceCount < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand();
        (*instanceCount)++;
    }
    return instance;
}

int main() {
    srand(time(0));
    int instanceCount = 0;

    Singleton* s1 = getInstance(&instanceCount);
    Singleton* s2 = getInstance(&instanceCount);

    printf("s1 data: %d\n", s1->data);
    printf("s2 data: %d\n", s2->data);

    if (s1 == s2) {
        printf("s1 and s2 are the same instance\n");
    } else {
        printf("s1 and s2 are different instances\n");
    }

    return 0;
}