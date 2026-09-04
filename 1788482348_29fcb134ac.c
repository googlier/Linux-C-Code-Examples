#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer Pattern
typedef struct Observer {
    int data;
    struct Observer *next;
} Observer;

typedef struct Subject {
    Observer *observers;
    int value;
} Subject;

Subject* createSubject() {
    Subject *s = malloc(sizeof(Subject));
    s->observers = NULL;
    s->value = 0;
    return s;
}

Observer* createObserver(int data) {
    Observer *o = malloc(sizeof(Observer));
    o->data = data;
    o->next = NULL;
    return o;
}

void addObserver(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void removeObserver(Subject *s, Observer *o) {
    Observer *temp = s->observers;
    Observer *prev = NULL;

    if (temp != NULL && temp == o) {
        s->observers = temp->next;
        free(temp);
        return;
    }

    while (temp != NULL && temp != o) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return;

    prev->next = temp->next;
    free(temp);
}

void notifyObservers(Subject *s) {
    Observer *temp = s->observers;
    while (temp != NULL) {
        printf("Observer with data %d received value %d\n", temp->data, s->value);
        temp = temp->next;
    }
}

void setValue(Subject *s, int value) {
    s->value = value;
    notifyObservers(s);
}

int main() {
    srand(time(NULL));

    Subject *s = createSubject();
    Observer *o1 = createObserver(rand() % 100);
    Observer *o2 = createObserver(rand() % 100);
    Observer *o3 = createObserver(rand() % 100);

    addObserver(s, o1);
    addObserver(s, o2);
    addObserver(s, o3);

    setValue(s, rand() % 100);

    removeObserver(s, o2);

    setValue(s, rand() % 100);

    free(s);
    free(o1);
    free(o2);
    free(o3);

    return 0;
}