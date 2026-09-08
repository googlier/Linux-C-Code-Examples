#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
struct Observer {
    void (*update)(int);
};

void register_observer(struct Observer *observer, void (*update)(int)) {
    observer->update = update;
}

void notify_observers(int value) {
    struct Observer observers[10];
    for (int i = 0; i < 10; i++) {
        if (observers[i].update) {
            observers[i].update(value);
        }
    }
}

void observer1(int value) {
    printf("Observer 1: %d\n", value);
}

void observer2(int value) {
    printf("Observer 2: %d\n", value);
}

// Singleton Pattern
struct Singleton {
    static struct Singleton *instance;
    int data;
};

struct Singleton *Singleton::instance = NULL;

struct Singleton *get_instance() {
    if (instance == NULL) {
        instance = (struct Singleton *)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Subject Pattern
struct Subject {
    struct Observer observers[10];
};

void Subject::register_observer(struct Observer *observer) {
    register_observer(&observers[observer - observers], observer->update);
}

void Subject::notify_observers(int value) {
    notify_observers(value);
}

int main() {
    srand(time(NULL));
    struct Subject subject;
    struct Observer observer1, observer2;

    register_observer(&observer1, observer1);
    register_observer(&observer2, observer2);

    subject.register_observer(&observer1);
    subject.register_observer(&observer2);

    int value = rand() % 100;
    subject.notify_observers(value);

    struct Singleton *singleton = get_instance();
    singleton->data = value;

    printf("Singleton data: %d\n", singleton->data);

    return 0;
}