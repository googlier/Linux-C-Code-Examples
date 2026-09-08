#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getSingleton() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Singleton* s1 = getSingleton();
    struct Singleton* s2 = getSingleton();
    if (s1 == s2) {
        printf("Singleton Pattern works correctly. Data: %d\n", s1->data);
    } else {
        printf("Singleton Pattern failed.\n");
    }
    return 0;
}