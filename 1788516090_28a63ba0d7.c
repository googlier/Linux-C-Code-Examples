#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    int value;
    Observer* observers[10];
    int observerCount;
} Subject;

void add_observer(Subject* s, Observer* o) {
    s->observers[s->observerCount++] = o;
}

void notify_observers(Subject* s) {
    for (int i = 0; i < s->observerCount; i++) {
        s->observers[i]->update(s->value);
    }
}

void update_value(Subject* s, int value) {
    s->value = value;
    notify_observers(s);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.value = 0;
    subject.observerCount = 0;

    Observer observer1 = { .update = (void (*)(int))printf };
    Observer observer2 = { .update = (void (*)(int))printf };

    add_observer(&subject, &observer1);
    add_observer(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        update_value(&subject, getInstance()->value);
    }

    return 0;
}