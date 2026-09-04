#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* (*getInstance)(void);
};

struct Singleton* getInstance(void) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
        instance->getInstance = getInstance;
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Singleton* s1 = getInstance();
    struct Singleton* s2 = getInstance();
    printf("s1 data: %d, s2 data: %d\n", s1->data, s2->data);
    if (s1 == s2) {
        printf("s1 and s2 are the same instance\n");
    } else {
        printf("s1 and s2 are different instances\n");
    }
    free(s1);
    return 0;
}