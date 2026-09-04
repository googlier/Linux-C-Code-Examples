#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton* instances[MAX_INSTANCES];
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instance;
    static int count = 0;
    if (count < MAX_INSTANCES && instance.instances[count] == NULL) {
        instance.data = data;
        instance.instances[count] = &instance;
        count++;
    }
    return instance.instances[0];
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton* singleton = getInstance(data);
    printf("Singleton data: %d\n", singleton->data);
    return 0;
}