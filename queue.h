#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

#define WORD_LENGTH 5
#define MAX_GUESSES 6

/* تمثيل تخمين واحد */
typedef struct {
    char guess[WORD_LENGTH + 1];
} Guess;

/* طابور بسيط دائري لحفظ التخمينات (FIFO) */
typedef struct {
    Guess data[MAX_GUESSES];
    int front;
    int rear;
    int count;
} Queue;

/* دوال الطابور */
void initQueue(Queue* q);
int isFull(Queue* q);
int isEmpty(Queue* q);
void enqueue(Queue* q, const char* word);
Guess dequeue(Queue* q);

#endif /* QUEUE_H */