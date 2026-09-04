#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMS 10

static int* nums = NULL;
static int count = 0;

int get_number(int idx) {
    if (idx < 0 || idx >= count) return -1;
    return nums[idx];
}

void set_number(int idx, int value) {
    if (idx < 0 || idx >= count) return;
    nums[idx] = value;
}

int add_number(int value) {
    if (count == MAX_NUMS) return -1;
    nums[count++] = value;
    return 0;
}

void init_numbers() {
    nums = (int*)malloc(MAX_NUMS * sizeof(int));
    for (int i = 0; i < MAX_NUMS; i++) {
        nums[i] = rand() % 100;
    }
    count = MAX_NUMS;
}

void free_numbers() {
    free(nums);
}

int main() {
    srand(time(NULL));
    init_numbers();

    int idx = rand() % count;
    int new_value = rand() % 100;

    printf("Original value at index %d: %d\n", idx, get_number(idx));
    set_number(idx, new_value);
    printf("New value at index %d: %d\n", idx, get_number(idx));

    int value_to_add = rand() % 100;
    if (add_number(value_to_add) == 0) {
        printf("Added new value %d at index %d\n", value_to_add, count - 1);
    } else {
        printf("Failed to add new value\n");
    }

    free_numbers();
    return 0;
}