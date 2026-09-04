#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instance_count;
    int* data;
} Singleton;

Singleton* get_instance() {
    static Singleton* instance = NULL;
    static int initialized = 0;
    if (!initialized) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance_count = 0;
        instance->data = (int*)malloc(MAX_INSTANCES * sizeof(int));
        initialized = 1;
    }
    if (instance->instance_count >= MAX_INSTANCES) {
        printf("Instance limit reached!\n");
        exit(1);
    }
    instance->instance_count++;
    return instance;
}

void add_data(Singleton* s, int value) {
    if (s->instance_count > MAX_INSTANCES) {
        printf("No instance available!\n");
        exit(1);
    }
    s->data[s->instance_count - 1] = value;
}

void display_data(Singleton* s) {
    for (int i = 0; i < s->instance_count - 1; i++) {
        printf("%d ", s->data[i]);
    }
    if (s->instance_count > 0) {
        printf("%d", s->data[s->instance_count - 1]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Singleton* s = get_instance();
    int value = rand() % 100;
    add_data(s, value);
    display_data(s);

    return 0;
}