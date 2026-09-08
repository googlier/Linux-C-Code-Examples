#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
#define MAX_SUBSCRIBERS 10

typedef struct {
    int value;
} Subject;

typedef struct {
    void (*update)(void*);
    void* data;
} Observer;

Observer observers[MAX_SUBSCRIBERS];
int observer_count = 0;

void add_observer(Observer observer) {
    if (observer_count < MAX_SUBSCRIBERS) {
        observers[observer_count++] = observer;
    }
}

void notify_observers(int new_value) {
    for (int i = 0; i < observer_count; i++) {
        observers[i].update(observers[i].data, new_value);
    }
}

// Subject update function
void subject_update(Subject* subject, int new_value) {
    subject->value = new_value;
    notify_observers(subject->value);
}

// Observer update function
void observer_update(void* data, int new_value) {
    printf("Observer received: %d\n", new_value);
}

int main() {
    srand(time(NULL));
    Subject subject = {0};
    Observer observer = {observer_update, NULL};
    add_observer(observer);

    for (int i = 0; i < 5; i++) {
        int new_value = rand() % 100;
        subject_update(&subject, new_value);
        sleep(1); // Simulate time passing
    }

    return 0;
}