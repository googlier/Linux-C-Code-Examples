#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMS 100
#define MAX_LEN 50

typedef struct {
    int numbers[MAX_NUMS];
    int count;
} NumberSet;

void initSet(NumberSet *set) {
    set->count = 0;
}

void addNumber(NumberSet *set, int number) {
    if (set->count < MAX_NUMS) {
        set->numbers[set->count++] = number;
    }
}

void shuffleSet(NumberSet *set) {
    srand(time(NULL));
    for (int i = set->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = set->numbers[i];
        set->numbers[i] = set->numbers[j];
        set->numbers[j] = temp;
    }
}

void printSet(NumberSet *set) {
    for (int i = 0; i < set->count; i++) {
        printf("%d ", set->numbers[i]);
    }
    printf("\n");
}

int main() {
    NumberSet set;
    initSet(&set);

    for (int i = 0; i < 20; i++) {
        addNumber(&set, rand() % 100);
    }

    shuffleSet(&set);

    printSet(&set);

    return 0;
}