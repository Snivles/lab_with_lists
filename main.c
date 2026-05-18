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
      current->after = PtrIx;
      PtrIx->before = current;}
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
        else{
        (PtrIx->after) =current->after;
        (current->after)->before = PtrIx;
        (current->after) = PtrIx;
        PtrIx->before = current;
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
        struct point *newtail = current;
        current = current->before;
        current->after = NULL;
        free(newtail);
        return *list;}

      else{
      free(current);
      *list = NULL;
      return (*list);}
  }
}

struct point * DelPoZnach(struct point **list,int x,int y){
  if (*list == NULL){return NULL;}

  struct point *current = Find(*list,x,y);
  if (current == NULL){return NULL;}
  if (current == *list){
    if (current->after != NULL){
      current = current->after;
      current->before = NULL;
      free(*list);
      *list = current;
      return *list;
    }
    else{
      free(*list);
      return *list;}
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


struct point * DelatKpos(struct point **list,int k){
    if (*list == NULL){return NULL;}
    else{
        struct point *current = *list;
        if (k ==0 && current ->after != NULL){
          (*list)= current->after;
          (*list)->before = NULL;
          free(current);
          return *list;
        }
        else if (k==0 && current->after == NULL){
          free(current);
          *list = NULL;
          return (*list);
        }
        int count = 0;
        while((current->after) != NULL && count < (k)){
          current= current->after;
          count++;}
        if (count == k){
        struct point *save = (current);
        current = current->before;
        current->after = save->after;
        if((save->after)!= NULL){
          (save->after)->before= (save->before);
          free(save);
          return *list;}
        else{
          current->after = NULL;
          free(save);
          return *list;
}
        return *list;
        }
        else{
        return NULL;
        }
    }
  return NULL;
}



bool Clear(struct point **list){
  if (*list == NULL){return false;}
  while (DelHead(list));
  *list = NULL;
  return true;
}





bool PrintList(struct point **list){
  if (*list == NULL){printf("empty\n"); return false;}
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
  // struct point *head = NULL;
  // AddToHead(&head,2,2);
  // PrintList(&head);
  // Clear(&head);

  struct point *head = NULL;
  DelHead(&head);
  PrintList(&head);
  Clear(&head);
  // struct point *head = NULL;
  // AddToTail(&head,2,2);
  // PrintList(&head);
  // Clear(&head);


  // struct point *head = NULL;
  // AddToHead(&head,1,1);
  // AddPosleZnach(&head,2,2,2,2);
  // PrintList(&head);
  // Clear(&head);


  // struct point *head = NULL;
  // AddatKpos(&head,2,2,2);
  // PrintList(&head);
  // Clear(&head);


  //    for (int i = 0; i < 15; i++){
  //        AddatKpos(&head, i, i,i);}
  // head= Find(head,1,1);
  // DelatKpos(&head,2);
  // PrintList(&head);



  // head = Find(head,0,0);
  //    for (int i = 0; i < 15; i++){
  //        DelatKpos(&head, 0);}
  // PrintList(&head);

  // AddToHead(&head,2,2);
  // PrintList(&head);
  // AddToHead(&head,3,3);
  // PrintList(&head);
  // AddPosleZnach(&head,4,4,3,3);
  // DelHead(&head);
  // DelHead(&head);
  // DelHead(&head);

  // AddToHead(&head,2,2);
  // AddPeredZnach(&head,3,3,2,2);
  // AddToTail(&head,4,4);
  // AddPosleZnach(&head,5,5,4,4);
  // PrintList(&head);
  // DelPoZnach(&head,3,3);
  // DelatKpos(&head,1);
  // struct point *ptrIx = NULL;
  // ptrIx = head;
  // while (ptrIx){
  // printf("point(%d,%d)", ptrIx->x, ptrIx->y);
  // ptrIx = ptrIx->after;}
  // printf("\n");
  // Clear(&head);

  //AddPeredZnach(&head,16,25,1,2);

  //AddPosleZnach(&head,25,16,1,2);

  //AddatKpos(&head,5,5,0);

  //DelTail(&head);

  // AddToHead(&head,10,11);
  // AddPeredZnach(&head,15,15,10,11);
  // DelPoZnach(&head,15,15);
  // AddPosleZnach(&head,20,20,10,11);
  // DelHead(&head);

  // AddToTail(&head,19,19);
  // AddPosleZnach(&head,20,20,19,19);
  // DelTail(&head);
  // DelPoZnach(&head,3,6);
  // DelPoZnach(&head,1,2);
  // DelPoZnach(&head,19,19);
  // DelHead(&head);


  // AddToTail(&head,19,19);
  // AddPosleZnach(&head,20,20,19,19);
  // Clear(&head);

  // AddToHead(&head,2,2);
  // AddToHead(&head,3,3);
  // AddToHead(&head,4,4);
  // AddatKpos(&head,5,5,2);
  // AddPeredZnach(&head,8,8,5,5);
  // printf("\n");
  // printf("---------");
  // printf("%p",Find(head,4,4));
  // printf("---------");
  // printf("\n");

  // struct point *ptrIx = NULL;
  // ptrIx = head;
  // while (ptrIx){
  // printf("point(%d,%d)", ptrIx->x, ptrIx->y);
  // ptrIx = ptrIx->after;}
  // printf("\n");
}
