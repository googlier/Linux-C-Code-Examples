#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* strategy_execute(void* data) {
    int num = *(int*)data;
    if (num % 2 == 0) {
        printf("Number is even\n");
    } else {
        printf("Number is odd\n");
    }
    return NULL;
}

void* factory_create_strategy(int strategy_type, void* data) {
    if (strategy_type == 1) {
        return strategy_execute;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;
    void* strategy = factory_create_strategy(1, &num);
    if (strategy) {
        strategy(&num);
    }
    return 0;
}