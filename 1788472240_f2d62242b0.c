#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* (*strategy[])(void) = {NULL, NULL, NULL, NULL};
void* context = NULL;

void* strategy1(void) {
    printf("Executing strategy 1\n");
    return NULL;
}

void* strategy2(void) {
    printf("Executing strategy 2\n");
    return NULL;
}

void* strategy3(void) {
    printf("Executing strategy 3\n");
    return NULL;
}

void* strategy4(void) {
    printf("Executing strategy 4\n");
    return NULL;
}

void set_strategy(int id) {
    switch(id) {
        case 1: strategy[0] = strategy1; break;
        case 2: strategy[0] = strategy2; break;
        case 3: strategy[0] = strategy3; break;
        case 4: strategy[0] = strategy4; break;
        default: strategy[0] = NULL; break;
    }
}

void execute_strategy(void) {
    if(strategy[0] != NULL) {
        strategy[0]();
    }
}

int main() {
    srand(time(NULL));
    int random_id = rand() % 4 + 1;
    set_strategy(random_id);
    execute_strategy();
    return 0;
}