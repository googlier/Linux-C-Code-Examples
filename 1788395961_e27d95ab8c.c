#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int value;
    struct Observer *next;
} Observer;

typedef struct Subject {
    Observer *head;
    int state;
} Subject;

void attach(Subject *s, Observer *o) {
    if (s->head == NULL) {
        s->head = o;
        o->next = NULL;
    } else {
        Observer *temp = s->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = o;
        o->next = NULL;
    }
}

void notify(Subject *s) {
    Observer *temp = s->head;
    while (temp != NULL) {
        temp->value = s->state;
        temp = temp->next;
    }
}

// Problem: Generate a random number between 1 and 100 and notify all observers when the number changes

int main() {
    srand(time(NULL));
    Subject subject = {NULL, 0};
    Observer observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].value = 0;
    }

    attach(&subject, &observers[0]);
    attach(&subject, &observers[1]);
    attach(&subject, &observers[2]);
    attach(&subject, &observers[3]);
    attach(&subject, &observers[4]);

    int randomNum = 0;
    while (1) {
        randomNum = (rand() % 100) + 1;
        subject.state = randomNum;
        notify(&subject);
        printf("New random number: %d\n", randomNum);
        for (int i = 0; i < 5; i++) {
            printf("Observer %d: %d\n", i, observers[i].value);
        }
        sleep(1);
    }

    return 0;
}