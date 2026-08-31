#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static int* shared_resource = NULL;

int* get_shared_resource() {
    if (instance_count >= MAX_INSTANCES) {
        printf("Error: Singleton limit reached\n");
        exit(EXIT_FAILURE);
    }
    if (shared_resource == NULL) {
        shared_resource = (int*)malloc(sizeof(int));
        *shared_resource = rand() % 100;
        instance_count++;
    }
    return shared_resource;
}

// Observer Design Pattern
#define MAX_OBSERVERS 5
static int observer_count = 0;
static void (*observers[MAX_OBSERVERS])(int) = {NULL};

void register_observer(void (*observer)(int)) {
    if (observer_count >= MAX_OBSERVERS) {
        printf("Error: Observer limit reached\n");
        exit(EXIT_FAILURE);
    }
    observers[observer_count++] = observer;
}

void notify_observers(int value) {
    for (int i = 0; i < observer_count; i++) {
        if (observers[i] != NULL) {
            observers[i](value);
        }
    }
}

void observer1(int value) {
    printf("Observer 1 received: %d\n", value);
}

void observer2(int value) {
    printf("Observer 2 received: %d\n", value);
}

int main() {
    srand(time(NULL));

    int* resource = get_shared_resource();
    printf("Initial Resource Value: %d\n", *resource);

    register_observer(observer1);
    register_observer(observer2);

    *resource += rand() % 50;
    notify_observers(*resource);

    *resource += rand() % 50;
    notify_observers(*resource);

    free(shared_resource);
    return 0;
}