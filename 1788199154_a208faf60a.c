#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*get_data)();
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if(instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->get_data = &getInstance->data;
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Data: %d\n", singleton->get_data());
    return 0;
}