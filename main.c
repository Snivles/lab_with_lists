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
        for(current = *list; (current->after && (current->x != xx || current->y != yy));current = current->after);

        if (current->after == NULL){
      current->after = PtrIx;
      PtrIx->before = current;
        }
        else{ // для конца
        (PtrIx->after) =current->after;
        current->after = PtrIx;
        PtrIx->before = current;
        (current->after) = PtrIx;
      }}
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
        for(current = *list; (current->after && (current->x != xx || current->y != yy));current = current->after);
        if (current==*list){
          PtrIx->after = *list;
          (*list)->before = PtrIx;
          *list=PtrIx;
        }
        else{
        PtrIx->before = current->before;
        (current->before)->after = PtrIx;
        PtrIx->after = current;
        current->before = PtrIx;
        }
      }
  return PtrIx;
}
  return NULL;
}




struct point * AddatKpos(struct point **list,int x,int y, int k){
  struct point *PtrIx = (struct point*) malloc(sizeof(struct point));
  if (PtrIx){
    PtrIx->x = x;
    PtrIx->y = y;
    PtrIx->before = NULL;
    PtrIx->after = NULL;

    if (*list == NULL){*list = PtrIx;}
      else{

        if (k ==0){
          PtrIx->after = *list;
          (*list)->before = PtrIx;
          *list=PtrIx;
          return PtrIx;
        }
        struct point *current = *list;
        int count = 0;
        while((current->after) != NULL && count < (k)){
          current= current->after;
          count++;}
        if (count == k){
        PtrIx->before = current->before;
        (current->before)->after = PtrIx;
        PtrIx->after = current;
        current->before = PtrIx;
}
        else{
        current->after = PtrIx;
        PtrIx->before = current;
        }
    }

  return PtrIx;
}
  return NULL;
}




struct point * Find(struct point *list,int x,int y){
  struct point *current = NULL;
  if (list == NULL){return NULL;}
    else{
        for(current = list; (current->after && (current->x != x || current->y != y));current = current->after);
        if (current->x != x || current->y != y){return NULL;}
        return current;}
  return NULL;
}





struct point * DelHead(struct point **list){
  if (*list == NULL){return NULL;}
    else{
      struct point *current = *list;

      if (current->after != NULL){
        (*list)= current->after;
        (*list)->before = NULL;
        free(current);
        return (*list);}

      else{
      free(current);
      *list = NULL;
      return (*list);}
  return NULL;
}
}



struct point * DelTail(struct point **list){
  if (*list == NULL){return NULL;}
    else{
      struct point *current = *list;
      for (current = *list; current->after; current = current->after);
      if (current->before != NULL){
        current = current->before;
        current->after = NULL;
        free((current->after));}

      else{
      current = NULL;
      free(*list);
      *list = current;}
    return current;
  return NULL;
}
}

struct point * DelPoZnach(struct point **list,int x,int y){
  if (*list == NULL){return NULL;}

  struct point *current = Find(*list,x,y); // адрес нужного элемента
  if (current == NULL){return NULL;}
  if (current == *list){
    if (current->after != NULL){
      current = current->after;
      current->before = NULL;
      free(*list);
      *list = current;
    }
    else{
      free(*list);}
    return *list;
  }
  else{
      if (current->after != NULL){
        struct point *save = current;
        current = current ->before;
        current->after = save->after;
        (save->after)->before = current;
        free(save);}
      else{
        current= current->before;
        current->after = NULL;
        free(current->after);}
}
  return current;

}






bool Clear(struct point **list){
  if (*list == NULL){return false;}
  while (DelHead(list));
  *list = NULL;
  return true;
}





bool PrintList(struct point **list){
  if (*list == NULL){printf("empty"); return false;}
  struct point *current = *list;
  for (current = *list; current->after; current = current->after){
      printf("adress - %p , before- %p after- %p ",current,current->before,current->after);
      printf("\n");}
  printf("adress - %p , before- %p after- %p ",current,current->before,current->after);
  printf("\n");
  return true;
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
  PrintList(&head);

  struct point *ptrIx = NULL;
  ptrIx = head;
  while (ptrIx){
  printf("point(%d,%d)", ptrIx->x, ptrIx->y);
  ptrIx = ptrIx->after;}
  printf("---------------\n");
  // AddToHead(&head,10,11);
  // AddPeredZnach(&head,15,15,10,11);
  // DelPoZnach(&head,15,15);
  // AddPosleZnach(&head,20,20,10,11);
  // DelHead(&head);
  PrintList(&head);
  ptrIx = NULL;
  ptrIx = head;
  while (ptrIx){
  printf("point(%d,%d)", ptrIx->x, ptrIx->y);
  ptrIx = ptrIx->after;}
}
