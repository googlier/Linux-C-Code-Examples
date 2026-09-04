#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Observer Pattern Implementation
    struct Observer {
        void (*update)(int);
    };

    struct Subject {
        int value;
        struct Observer* observers;
        int observer_count;
    };

    void attach(struct Subject* subject, struct Observer* observer) {
        subject->observers[subject->observer_count++] = observer;
    }

    void notify(struct Subject* subject) {
        for (int i = 0; i < subject->observer_count; i++) {
            subject->observers[i].update(subject->value);
        }
    }

    void update_value(struct Subject* subject, int new_value) {
        subject->value = new_value;
        notify(subject);
    }

    struct Observer observer1 = {.update = [](int value) { printf("Observer 1: %d\n", value); }};
    struct Observer observer2 = {.update = [](int value) { printf("Observer 2: %d\n", value); }};

    struct Subject subject = {.value = 0, .observers = (struct Observer*)malloc(sizeof(struct Observer) * ARRAY_SIZE), .observer_count = 0};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        update_value(&subject, arr[i]);
        sleep(1);
    }

    free(subject.observers);
    return 0;
}