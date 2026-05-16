#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


struct point {
 int x;
 int y;
 struct point *before;
 struct point *after;
};


bool AddToHead(struct point **list,int x, int y){
  struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
  if (PtrIx){
    PtrIx->x = x;
    PtrIx->y = y;
    PtrIx->after = NULL;
    PtrIx->before = NULL;

    if (*list == NULL){*list = PtrIx;}
    else{
      PtrIx->after = *list;
      (*list)->before = PtrIx;
      *list=PtrIx;}
    return true;
  }
  return false;
}

struct point * AddToTail(struct point **list,int x, int y){
  struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
  if (PtrIx){
    PtrIx->x = x;
    PtrIx->y = y;
    PtrIx->before = NULL;
    PtrIx->after = NULL;

    if (*list == NULL){*list = PtrIx;}
    else{
        struct point *current = *list;
        for (current = *list; current->after; current = current->after);
      current->after = PtrIx;//после элемента
      PtrIx->before = current;}// до элемента
    return PtrIx;
  }
  return NULL;
}



struct point * AddPosleZnach(struct point **list,int x,int y, int xx, int yy){
  struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
  if (PtrIx){
    PtrIx->x = x;
    PtrIx->y = y;
    PtrIx->before = NULL;
    PtrIx->after = NULL;

    if (*list == NULL){*list = PtrIx;}
      else{
        struct point *current = *list;
        for(current = *list; (current->after && (current->x != xx && current->y != yy));current = current->after);
        (PtrIx->after) =current->after;
        current->after = PtrIx;
        PtrIx->before = current;
        (current->after) = PtrIx;
      }
  return PtrIx;
}
  return NULL;
}

struct point * AddPeredZnach(struct point **list,int x,int y, int xx, int yy){
  struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
  if (PtrIx){
    PtrIx->x = x;
    PtrIx->y = y;
    PtrIx->before = NULL;
    PtrIx->after = NULL;

    if (*list == NULL){*list = PtrIx;}
      else{
        struct point *current = *list;
        for(current = *list; (current->after && (current->x != xx && current->y != yy));current = current->after);
        PtrIx->before = current->before;
        (current->before)->after = PtrIx;
        PtrIx->after = current;
        current->before = PtrIx;
      }
  return PtrIx;
}
  return NULL;
}

struct point * Find(struct point *list,int x,int y){
  struct point *current = NULL;
  if (list == NULL){return NULL;}
    else{
        for(current = list; (current->after && (current->x != x && current->y != y));current = current->after);}
  return current;
}

int main()
{
  struct point *head = NULL;
  struct point *el_a = (struct point*)malloc(sizeof( struct point));
  head = el_a;
  el_a->x = 1;
  el_a->y = 2;
  el_a->before = NULL;
  el_a->after = NULL;
  struct point *el_b = (struct point*)malloc(sizeof( struct point));
  el_b->x = 4;
  el_b->y = 5;
  el_b->before = NULL;
  el_b->after = NULL;
  struct point *el_c = (struct point*)malloc(sizeof( struct point));
  el_c->x = 3;
  el_c->y = 6;
  el_c->before = NULL;
  el_c->after = NULL;

  el_a->after =el_b;
  el_b->before = el_a;

  el_b->after = el_c;
  el_c->before = el_b;

  AddToHead(&head,9,9);
  AddPeredZnach(&head,6,6,4,5);
  AddPosleZnach(&head,5,5,4,5);
  struct point *ptrIx = NULL;
  ptrIx = head;
  while (ptrIx){
  printf("point(%d,%d)", ptrIx->x, ptrIx->y);
  ptrIx = ptrIx->after;}
}
