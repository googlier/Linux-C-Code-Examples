#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* get_instance() {
    static Singleton* instance[MAX_INSTANCES];
    srand(time(NULL));
    int index = rand() % MAX_INSTANCES;
    if (instance[index] == NULL) {
        instance[index] = (Singleton*)malloc(sizeof(Singleton));
        instance[index]->value = 0;
        instance[index]->instance_count = 1;
    } else {
        instance[index]->instance_count++;
    }
    return instance[index];
}

int main() {
    Singleton* s1 = get_instance();
    Singleton* s2 = get_instance();
    s1->value = 10;
    printf("Instance 1 value: %d\n", s1->value);
    printf("Instance 2 value: %d\n", s2->value);
    printf("Instance 1 count: %d\n", s1->instance_count);
    printf("Instance 2 count: %d\n", s2->instance_count);
    free(s1);
    free(s2);
    return 0;
}