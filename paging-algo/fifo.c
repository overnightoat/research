#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

typedef struct frame {
  int val;
  struct frame *next;
} frame_t;

typedef struct FIFO {
  const uint capacity;
  uint size;
  frame_t *head;
  frame_t *tail;
} FIFO_T;

struct FIFO FIFO(const uint capacity) {
  FIFO_T fifo = {
      .capacity = capacity,
      .size = 0,
      .head = NULL,
      .tail = NULL,
  };
  return fifo;
}

// [head] -> NULL
// [head] -> [a] -> ...
// [tail] -> NULL
//
// [head] -> []

int FIFOPop(FIFO_T **fifo) {
  if (*fifo == NULL) {
    return -1;
  }

  frame_t *head = (*fifo)->head;
  int head_val = head->val;

  frame_t *next = head->next;
  (*fifo)->head = next;
  free(head);

  if ((*fifo)->head == NULL) {
    (*fifo)->tail = NULL;
  }

  (*fifo)->size -= 1;
  return head_val;
}

void FIFOPush(FIFO_T *fifo, int val) {
  if (fifo == NULL) {
    printf("error: FIFO must not be NULL, ignore pushing");
    return;
  }

  if (fifo->capacity == 0) {
    printf("error: Capacity cannot be zero");
    return;
  }

  if (fifo->size >= fifo->capacity) {
    FIFOPop(&fifo);
  }

  if (fifo->head == NULL) {
    frame_t *head = (frame_t *)malloc(sizeof(frame_t));
    if (head == NULL) {
      printf("error: no memory for allocation");
      return;
    }

    head->val = val;
    head->next = NULL;

    fifo->head = head;
    fifo->tail = head;
  } else {
    frame_t *tail = (frame_t *)malloc(sizeof(frame_t));
    if (tail == NULL) {
      printf("error: no memory for allocation");
      return;
    }

    tail->val = val;
    tail->next = NULL;

    fifo->tail->next = tail;
    fifo->tail = tail;
  }

  fifo->size += 1;
}

void printFIFO(FIFO_T fifo) {
  frame_t *frame = fifo.head;
  while (frame != NULL) {
    printf("val: %d\n", frame->val);
    frame = frame->next;
  }
}

int main() {
  FIFO_T fifo = FIFO(3);
  FIFOPush(&fifo, 1);
  FIFOPush(&fifo, 2);
  FIFOPush(&fifo, 3);
  FIFOPush(&fifo, 4);
  FIFOPush(&fifo, 5);
  printFIFO(fifo);
}
