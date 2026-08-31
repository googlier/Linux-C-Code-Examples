#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton* instance = NULL;
struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if(instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = rand();
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Singleton* s1 = getInstance();
    struct Singleton* s2 = getInstance();
    printf("s1 data: %d\n", s1->data);
    printf("s2 data: %d\n", s2->data);
    printf("s1 == s2: %d\n", (s1 == s2));
    return 0;
}