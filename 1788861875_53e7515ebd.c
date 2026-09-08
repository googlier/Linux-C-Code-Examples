#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
};

struct Subject {
    Observer* observers[10];
    int num_observers;
    int state;
    void (*attach)(Subject*, Observer*);
    void (*detach)(Subject*, Observer*);
    void (*notify)(Subject*);
};

void attach(Subject* s, Observer* o) {
    s->observers[s->num_observers++] = o;
}

void detach(Subject* s, Observer* o) {
    for (int i = 0; i < s->num_observers; i++) {
        if (s->observers[i] == o) {
            for (int j = i; j < s->num_observers - 1; j++) {
                s->observers[j] = s->observers[j + 1];
            }
            s->num_observers--;
            break;
        }
    }
}

void notify(Subject* s) {
    for (int i = 0; i < s->num_observers; i++) {
        s->observers[i]->update(s->observers[i], s->state);
    }
}

void update(Observer* o, int state) {
    printf("Observer received state: %d\n", state);
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.attach = attach;
    subject.detach = detach;
    subject.notify = notify;
    subject.state = 0;
    subject.num_observers = 0;

    Observer observer1;
    Observer observer2;

    observer1.update = update;
    observer2.update = update;

    subject.attach(&subject, &observer1);
    subject.attach(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.state = rand() % 100;
        subject.notify(&subject);
        sleep(1);
    }

    subject.detach(&subject, &observer1);
    subject.detach(&subject, &observer2);

    return 0;
}