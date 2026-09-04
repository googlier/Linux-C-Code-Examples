#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    static int count = 0;
    if (count < MAX_INSTANCES && instance[count] == NULL) {
        instance[count++] = (Singleton*)malloc(sizeof(Singleton));
        instance[count - 1]->data = rand() % 100;
    }
    return instance[0];
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
    return 0;
}