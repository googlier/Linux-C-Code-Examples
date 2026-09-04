#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generate_random_number() {
    return rand() % (MAX_NUM + 1);
}

int main() {
    srand(time(0));
    int random_number = generate_random_number();
    printf("Random Number: %d\n", random_number);
    return 0;
}