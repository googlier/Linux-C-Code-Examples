#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(void*);
} Observer;

typedef struct Subject {
    Observer* observers[10];
    int count;
    void (*notify)(struct Subject*);
} Subject;

void Subject_addObserver(Subject* s, Observer* o) {
    s->observers[s->count++] = o;
}

void Subject_notify(Subject* s) {
    for (int i = 0; i < s->count; i++) {
        s->observers[i]->update(s);
    }
}

void Observer_update(void* data) {
    printf("Data changed: %d\n", *(int*)data);
}

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* Singleton_instance = NULL;

Singleton* Singleton_getInstance(int value) {
    if (Singleton_instance == NULL) {
        Singleton_instance = malloc(sizeof(Singleton));
        Singleton_instance->value = value;
    }
    return Singleton_instance;
}

// Command Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

typedef struct Receiver {
    void (*action)(int);
} Receiver;

void Receiver_doAction(int value) {
    printf("Action performed with value: %d\n", value);
}

void Command_execute(Command* c) {
    c->execute();
}

void Command_setAction(Command* c, void (*action)(int), int value) {
    c->execute = [action, value]() {
        action(value);
    };
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.count = 0;
    subject.notify = Subject_notify;

    Observer observer;
    observer.update = Observer_update;

    Subject_addObserver(&subject, &observer);

    Singleton* singleton = Singleton_getInstance(rand());
    printf("Singleton value: %d\n", singleton->value);

    Receiver receiver;
    receiver.action = Receiver_doAction;

    Command command;
    Command_setAction(&command, receiver.action, singleton->value);
    Command_execute(&command);

    Subject_notify(&subject);

    return 0;
}