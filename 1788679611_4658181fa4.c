#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int occurrences;
} WordCount;

void insertionSort(WordCount arr[], int n) {
    for (int i = 1; i < n; i++) {
        WordCount key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].occurrences < key.occurrences) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    srand(time(NULL));
    FILE *file = fopen("/usr/share/dict/words", "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordCount wordCount[100];
    int index = 0;

    char line[MAX_WORD_LEN];
    while (fgets(line, sizeof(line), file)) {
        char *word = strtok(line, "\n");
        int i;
        for (i = 0; i < index; i++) {
            if (strcmp(wordCount[i].word, word) == 0) {
                wordCount[i].occurrences++;
                break;
            }
        }
        if (i == index) {
            strcpy(wordCount[index].word, word);
            wordCount[index].occurrences = 1;
            index++;
        }
    }

    fclose(file);

    insertionSort(wordCount, index);

    for (int i = 0; i < index; i++) {
        printf("%s %d\n", wordCount[i].word, wordCount[i].occurrences);
    }

    return EXIT_SUCCESS;
}