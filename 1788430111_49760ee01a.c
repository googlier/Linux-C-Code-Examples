#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* get_instance() {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance[count].instance = instance;
        instance[count].data = rand() % 100;
        count++;
    }
    return instance[0].instance;
}

void print_data() {
    Singleton* instance = get_instance();
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));
    print_data();
    return 0;
}