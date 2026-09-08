#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 500

void shuffle(char *array, size_t n) {
    if (n > 1) {
        size_t i;
        for (i = n - 1; i > 0; i--) {
            size_t j = (size_t)rand() / (RAND_MAX / (i + 1));
            char t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

void reverse_words(char *sentence) {
    char *word = strtok(sentence, " ");
    while (word != NULL) {
        shuffle(word, strlen(word));
        word = strtok(NULL, " ");
    }
}

int main() {
    srand(time(NULL));
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    sentence[strcspn(sentence, "\n")] = '\0'; // Remove newline character
    reverse_words(sentence);
    printf("Reversed words: %s\n", sentence);
    return 0;
}