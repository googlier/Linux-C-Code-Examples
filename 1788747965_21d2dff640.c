#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));

    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("Data in s1: %d\n", s1->data);
    printf("Data in s2: %d\n", s2->data);

    if (s1 == s2) {
        printf("Both s1 and s2 are the same instance.\n");
    } else {
        printf("Both s1 and s2 are different instances.\n");
    }

    free(s1);
    free(s2);

    return 0;
}