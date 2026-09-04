#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
typedef struct Observer {
    void (*update)(struct Observer *, int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int state;
    Observer *observers;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject *subject, int newState) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, newState);
        observer = observer->next;
    }
}

void updateObserver(Observer *observer, int newState) {
    printf("Observer updated with state: %d\n", newState);
}

// Problem: Implement a simple game where a player can move left, right, up, or down on a 5x5 grid. The game should notify observers when the player moves.

int main() {
    srand(time(NULL));
    Subject game;
    game.state = 0;
    game.observers = NULL;

    Observer player1;
    player1.update = updateObserver;
    addObserver(&game, &player1);

    while (1) {
        printf("Current state: %d\n", game.state);
        printf("Move (1: left, 2: right, 3: up, 4: down, 5: quit): ");
        int move;
        scanf("%d", &move);
        if (move == 5) {
            break;
        }
        game.state = move;
        notifyObservers(&game, game.state);
    }

    return 0;
}