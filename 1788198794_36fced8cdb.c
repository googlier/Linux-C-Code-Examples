#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct Singleton {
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
    srand(time(NULL));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();
    printf("s1 data: %d\n", s1->data);
    printf("s2 data: %d\n", s2->data);
    if (s1 == s2) {
        printf("Both s1 and s2 point to the same instance\n");
    } else {
        printf("Error: s1 and s2 point to different instances\n");
    }
    free(s1);
    return 0;
}