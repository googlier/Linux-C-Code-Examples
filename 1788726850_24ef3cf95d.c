#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static int shared_resource = 0;

int get_resource() {
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        shared_resource = rand() % 100;
    }
    return shared_resource;
}

void release_resource() {
    if (instance_count > 0) {
        instance_count--;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        printf("Resource: %d\n", get_resource());
        release_resource();
    }

    return 0;
}