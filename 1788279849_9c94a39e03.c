#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Singleton* s1 = getInstance();
    struct Singleton* s2 = getInstance();

    printf("Data in Singleton instance: %d\n", s1->data);
    printf("Data in Singleton instance: %d\n", s2->data);

    if (s1 == s2) {
        printf("Both variables point to the same instance\n");
    } else {
        printf("Different instances\n");
    }

    return 0;
}