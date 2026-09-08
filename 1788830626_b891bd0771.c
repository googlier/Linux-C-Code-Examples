#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
} Word;

typedef struct {
    Word words[MAX_WORD_LENGTH];
    int count;
} WordList;

void addWord(WordList *list, char *word) {
    if (list->count < MAX_WORD_LENGTH) {
        strcpy(list->words[list->count].word, word);
        list->count++;
    }
}

void shuffleWords(WordList *list) {
    for (int i = list->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Word temp = list->words[i];
        list->words[i] = list->words[j];
        list->words[j] = temp;
    }
}

void printWords(WordList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("%s\n", list->words[i].word);
    }
}

int main() {
    srand(time(0));

    WordList list;
    list.count = 0;

    addWord(&list, "Apple");
    addWord(&list, "Banana");
    addWord(&list, "Cherry");
    addWord(&list, "Date");
    addWord(&list, "Elderberry");

    shuffleWords(&list);

    printWords(&list);

    return 0;
}