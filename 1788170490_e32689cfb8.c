#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* get_instance() {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer *next;
} Observer;

void register_observer(Observer *observer) {
    static Observer *head = NULL;
    observer->next = head;
    head = observer;
}

void notify_observers(int value) {
    Observer *observer = get_instance()->instance->next;
    while (observer != NULL) {
        observer->update(observer, value);
        observer = observer->next;
    }
}

void update_observer(Observer *observer, int value) {
    printf("Observer: %d\n", value);
}

int main() {
    srand(time(NULL));
    Singleton *singleton = get_instance();
    singleton->value = rand() % 100;

    Observer observer1 = {update_observer, NULL};
    Observer observer2 = {update_observer, NULL};

    register_observer(&observer1);
    register_observer(&observer2);

    notify_observers(singleton->value);

    return 0;
}