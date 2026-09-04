#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

int create_int() {
    return rand();
}

Factory factory = {create_int};

// Singleton Design Pattern
int *singleton_instance = NULL;

int get_singleton() {
    if (singleton_instance == NULL) {
        singleton_instance = (int *)malloc(sizeof(int));
        *singleton_instance = rand();
    }
    return *singleton_instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)();
} Observer;

Observer *head = NULL;

void register_observer(Observer *obs) {
    if (head == NULL) {
        head = obs;
    } else {
        Observer *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = obs;
    }
}

void notify_observers() {
    Observer *current = head;
    while (current != NULL) {
        current->update();
        current = current->next;
    }
}

void observer_update() {
    printf("Observer received update: %d\n", get_singleton());
}

int main() {
    srand(time(NULL));

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = factory.create();
    }

    Observer obs = {NULL, observer_update};
    register_observer(&obs);

    notify_observers();

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}