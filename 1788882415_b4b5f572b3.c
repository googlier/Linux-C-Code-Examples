#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* observer_update(void* data) {
    int* value = (int*)data;
    (*value)++;
    printf("Observer updated value: %d\n", *value);
    return NULL;
}

void subject_notify(void* observer, void* data) {
    observer_update(data);
}

void* observer_pattern() {
    int value = 0;
    subject_notify(observer_pattern, &value);
    return NULL;
}

int main() {
    srand(time(NULL));
    observer_pattern();
    return 0;
}