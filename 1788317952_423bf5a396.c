#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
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
    srand(time(NULL));

    struct Singleton* s1 = getSingleton();
    struct Singleton* s2 = getSingleton();

    printf("Singleton data: %d\n", s1->data);

    if (s1 == s2) {
        printf("Both variables point to the same instance\n");
    } else {
        printf("Both variables point to different instances\n");
    }

    free(s1); // Clean up
    return 0;
}