#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton *instance = NULL;
struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Singleton *s = getInstance();
    printf("Data: %d\n", s->data);
    return 0;
}