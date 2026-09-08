#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* observer_pattern() {
    srand(time(NULL));
    int event = rand() % 3;

    if (event == 0) {
        printf("Event: Update\n");
    } else if (event == 1) {
        printf("Event: Notify\n");
    } else {
        printf("Event: Broadcast\n");
    }

    return NULL;
}

int main() {
    observer_pattern();
    return 0;
}