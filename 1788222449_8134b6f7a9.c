#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Observer Pattern
typedef struct Observer Observer;
struct Observer {
    void (*update)(int);
    Observer* next;
};

void notify_observers(Observer* head, int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void register_observer(Observer** head, Observer* observer) {
    observer->next = *head;
    *head = observer;
}

// Subject
typedef struct Subject Subject;
struct Subject {
    int value;
    Observer* observers;
};

void set_value(Subject* subject, int value) {
    subject->value = value;
    notify_observers(subject->observers, value);
}

// Concrete Observer
void print_value(int value) {
    printf("Value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observers[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        observers[i].update = print_value;
        register_observer(&subject.observers, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        int random_value = rand() % 100;
        set_value(&subject, random_value);
        sleep(1);
    }

    return 0;
}