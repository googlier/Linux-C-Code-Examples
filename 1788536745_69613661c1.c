#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generate_random_number() {
    return rand() % (MAX_NUM + 1);
}

void display_result(int num) {
    printf("Random Number: %d\n", num);
}

int main() {
    srand(time(0));
    int random_number = generate_random_number();
    display_result(random_number);
    return 0;
}