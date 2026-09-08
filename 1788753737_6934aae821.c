#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
static struct Singleton* instance = NULL;
struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % MAX_NUM;
    }
    return instance;
}

int main() {
    srand(time(0));

    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}