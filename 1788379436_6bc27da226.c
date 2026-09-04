#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    instance.data = rand();
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
} Observer;

typedef struct Subject {
    int value;
    Observer* observers[10];
    int observerCount;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* s, Observer* o) {
    s->observers[s->observerCount++] = o;
}

void detach(Subject* s, Observer* o) {
    for (int i = 0; i < s->observerCount; i++) {
        if (s->observers[i] == o) {
            for (int j = i; j < s->observerCount - 1; j++) {
                s->observers[j] = s->observers[j + 1];
            }
            s->observerCount--;
            break;
        }
    }
}

void notify(Subject* s) {
    for (int i = 0; i < s->observerCount; i++) {
        s->observers[i]->update(s->observers[i]);
    }
}

void update(Observer* o) {
    printf("Observer updated with value: %d\n", Singleton* s = getSingleton(); s->data);
}

int main() {
    srand(time(NULL));
    Subject s;
    Observer o;
    s.attach(&s, &o);
    s.value = rand();
    notify(&s);
    return 0;
}