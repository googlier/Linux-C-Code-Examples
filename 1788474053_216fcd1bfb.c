#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));

    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("s1 data: %d\n", s1->data);
    printf("s2 data: %d\n", s2->data);

    printf("s1 and s2 are %s\n", s1 == s2 ? "the same" : "different");

    return 0;
}