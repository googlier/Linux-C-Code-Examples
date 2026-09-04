#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance_count = 0;
    }
    instance->instance_count++;
    if (instance->instance_count > MAX_INSTANCE) {
        printf("Only one instance allowed\n");
        exit(1);
    }
    return instance;
}

void set_data(Singleton* instance, int value) {
    instance->data = value;
}

int get_data(Singleton* instance) {
    return instance->data;
}

int main() {
    srand(time(NULL));

    Singleton* s = getInstance();
    set_data(s, rand() % 100);

    printf("Random data: %d\n", get_data(s));

    return 0;
}