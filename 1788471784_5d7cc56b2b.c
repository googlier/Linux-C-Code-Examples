#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    char data[MAX_LEN];
    int count;
} Frequency;

void count_chars(char *str, Frequency *freq) {
    for (int i = 0; str[i] != '\0'; i++) {
        freq[str[i] - 'a'].count++;
    }
}

int compare(const void *a, const void *b) {
    Frequency *fa = (Frequency *)a;
    Frequency *fb = (Frequency *)b;
    return fb->count - fa->count;
}

int main() {
    srand(time(NULL));
    char str[MAX_LEN];
    Frequency freq[26] = {0};

    // Generate a random string
    for (int i = 0; i < MAX_LEN; i++) {
        str[i] = 'a' + rand() % 26;
    }
    str[MAX_LEN - 1] = '\0';

    count_chars(str, freq);

    qsort(freq, 26, sizeof(Frequency), compare);

    for (int i = 0; i < 26; i++) {
        if (freq[i].count > 0) {
            printf("%c: %d\n", 'a' + i, freq[i].count);
        }
    }

    return 0;
}