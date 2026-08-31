#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LEN 50
#define MAX_SENTENCE_LEN 200

typedef struct {
    char word[MAX_WORD_LEN];
} Word;

typedef struct {
    Word words[MAX_WORD_LEN];
    int count;
} Sentence;

void initSentence(Sentence *s) {
    s->count = 0;
}

void addWord(Sentence *s, char *word) {
    if (s->count < MAX_WORD_LEN) {
        strcpy(s->words[s->count].word, word);
        s->count++;
    }
}

void shuffleSentence(Sentence *s) {
    srand(time(NULL));
    for (int i = s->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Word temp = s->words[i];
        s->words[i] = s->words[j];
        s->words[j] = temp;
    }
}

void printSentence(Sentence *s) {
    for (int i = 0; i < s->count; i++) {
        printf("%s ", s->words[i].word);
    }
    printf("\n");
}

int main() {
    Sentence sentence;
    initSentence(&sentence);

    addWord(&sentence, "The");
    addWord(&sentence, "quick");
    addWord(&sentence, "brown");
    addWord(&sentence, "fox");
    addWord(&sentence, "jumps");
    addWord(&sentence, "over");
    addWord(&sentence, "the");
    addWord(&sentence, "lazy");
    addWord(&sentence, "dog");

    shuffleSentence(&sentence);

    printSentence(&sentence);

    return 0;
}