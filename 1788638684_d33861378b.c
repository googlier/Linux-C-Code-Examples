#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static void* instances[MAX_INSTANCES];

void* singleton_new(size_t size, void* (*constructor)(void)) {
    if (instance_count >= MAX_INSTANCES) {
        return NULL;
    }
    void* instance = constructor();
    instances[instance_count++] = instance;
    return instance;
}

void singleton_free_all() {
    for (int i = 0; i < instance_count; i++) {
        free(instances[i]);
    }
    instance_count = 0;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(void*);
} Observer;

void observer_notify(Observer* observer, void* data) {
    while (observer != NULL) {
        observer->update(data);
        observer = observer->next;
    }
}

void observer_add(Observer** head, Observer* new_observer) {
    if (*head == NULL) {
        *head = new_observer;
    } else {
        Observer* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_observer;
    }
}

// Problem: Implement a simple counter that can be incremented and observed
typedef struct Counter {
    int value;
    Observer* observers;
} Counter;

void counter_new(Counter* counter) {
    counter->value = 0;
    counter->observers = NULL;
}

void counter_increment(Counter* counter) {
    counter->value++;
    observer_notify(counter->observers, counter);
}

void counter_observer_update(void* data) {
    Counter* counter = (Counter*)data;
    printf("Counter value: %d\n", counter->value);
}

int main() {
    srand(time(NULL));

    Counter* counter = (Counter*)singleton_new(sizeof(Counter), (void* (*)(void))counter_new);
    observer_add(&counter->observers, (Observer*)malloc(sizeof(Observer)));
    ((Observer*)counter->observers)->update = counter_observer_update;

    for (int i = 0; i < 5; i++) {
        counter_increment(counter);
    }

    singleton_free_all();

    return 0;
}