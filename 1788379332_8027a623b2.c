#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton getInstance(int v) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = v;
    }
    return instance;
}

void freeSingleton() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Observer Pattern
struct Observer {
    int id;
    void (*update)(struct Observer*);
    struct Observer* next;
};

struct Subject {
    struct Observer* observers;
};

void addObserver(struct Subject* s, struct Observer* o) {
    if (s->observers == NULL) {
        s->observers = o;
    } else {
        struct Observer* temp = s->observers;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = o;
    }
}

void removeObserver(struct Subject* s, struct Observer* o) {
    if (s->observers == o) {
        s->observers = o->next;
    } else {
        struct Observer* temp = s->observers;
        while (temp->next != o) {
            temp = temp->next;
        }
        temp->next = o->next;
    }
}

void notifyObservers(struct Subject* s, int value) {
    struct Observer* temp = s->observers;
    while (temp != NULL) {
        temp->update(temp, value);
        temp = temp->next;
    }
}

void updateObserver(struct Observer* o, int value) {
    printf("Observer %d received value: %d\n", o->id, value);
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton value: %d\n", singleton->value);

    struct Subject subject;
    subject.observers = NULL;

    struct Observer observers[SIZE];
    for (int i = 0; i < SIZE; i++) {
        observers[i].id = i + 1;
        observers[i].update = updateObserver;
        observers[i].next = NULL;
        addObserver(&subject, &observers[i]);
    }

    notifyObservers(&subject, singleton->value);

    freeSingleton();

    return 0;
}