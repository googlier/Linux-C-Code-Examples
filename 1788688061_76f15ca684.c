#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));

    struct Singleton* s1 = getInstance();
    struct Singleton* s2 = getInstance();

    if (s1 == s2) {
        printf("Singleton Pattern: Both s1 and s2 point to the same instance.\n");
        printf("Data: %d\n", s1->data);
    } else {
        printf("Error: Singleton Pattern not implemented correctly.\n");
    }

    free(s1); // Freeing the allocated memory
    return 0;
}