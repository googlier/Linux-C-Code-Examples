#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*fetchData)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.fetchData == NULL) {
        instance.fetchData = fetchData;
        instance.data = rand() % 100;
    }
    return &instance;
}

int fetchData() {
    return rand() % 100;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Random Data: %d\n", instance->data);
    return 0;
}