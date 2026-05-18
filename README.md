# lab_with_lists

Постановка задачи: На практике мы изучили что такое структурный тип данных и списки. Мы разобрали Однонаправленные списки(списки, в которых каждый элемент знает своего соседа справа). Наша задача реализовать:
    1. Добавление в голову (bool AddToHead(struct point **list,int x, int y))
    2. Добавление в хвост (struct point * AddToTail(struct point **list,int x, int y))
    3. Добавление после заданными значениями(struct point * AddPosleZnach(struct point **list,int x,int y, int xx, int yy))
    4. Добавление перед заданных значений(struct point * AddPeredZnach(struct point **list,int x,int y, int xx, int yy))
    5. Добавление по k(struct point * AddatKpos(struct point **list,int x,int y, int k))
    6. Поиск узла(struct point * Find(struct point *list,int x,int y))
    7. Удаление головы(struct point * DelHead(struct point **list))
    8. Удаление хвоста(struct point * DelTail(struct point **list))
    9. Удаление по значению(struct point * DelPoZnach(struct point **list,int x,int y))
    10. Удаление по номеру(struct point * DelatKpos(struct point **list,int k))
    11. Очистка списка(включая голову) (bool Clear(struct point **list))
    12. Вывод списка(адреса) (bool PrintList(struct point **list))
    
Давайте коротенько рассмотрим каждую функцию отдельно:
1. AddToHead - Если список пустой, добавляет голову, если список не пустой обновляет
2. AddToTail - Если список пустой, добавляет голову, если список не пустой обновляет
3. AddPosleZnach - Если пустой, то новая голова, иначе ставит после уже записанного значения (работает и для хвоста)
4. AddPeredZnach - Если пустой, то новая голова, иначе ставит перед предыдущей головой
5. AddatKpos - Если список пустой, то новая голова, иначе ставит по позиции(0 позиция - голова , если узел есть с таким номером, то ставит на этот номер смещяя предыдущий номер вправо на 1, если номер превышает кол-во узлов, то это новый узел)
6. Find - Ищет по заданным x,y узел, если есть, то возвраащает его
7. DelHead - удаляет голову
8. DelTail - удаляет хвост
9. DelPoZnach - передаем значение узла , который нужно удалить и потом делаем связь между предыдущим и следующим относительно него
10. DelatKpos - удаляем по номеру (начиная с 0) и делаем аналогичную связь
11. Clear - функция которая вызывает каждый раз удаление головы тем самым высвобождая память
12. PrintList - функция вывода связи уздолв(нынешний адрес узла , адрес узла за ним, адрес узла перед ним)

В коде реализованы все функции и давайте рассмотрим тесты:

Тест , если список изначально пуст, мы добавляем голову выводим и очищаем:
  struct point *head = NULL;
  PrintList(&head);
  printf("\n");
  AddToHead(&head,2,2);
  PrintList(&head);
  Clear(&head);
  PrintList(&head);
  
Аналогичный тест для AddToTail:
  PrintList(&head);
  printf("\n");
  AddToTail(&head,2,2);
  PrintList(&head);
  Clear(&head);
  PrintList(&head);

Давайте разберем тест, в котором мы из пустого списка добавим сначала голову, перед головой еще узел, после головы узел и хвост и удалим центральные 2 элемента(бывшую голову и хвост):
  struct point *head = NULL;


  PrintList(&head);
  printf("\n");
  AddToHead(&head,2,2);
  AddPeredZnach(&head,3,3,2,2);
  AddToTail(&head,4,4);
  AddPosleZnach(&head,5,5,4,4);
  PrintList(&head);
  DelPoZnach(&head,3,3);
  DelatKpos(&head,1);
  PrintList(&head);
  struct point *ptrIx = NULL;
  ptrIx = head;
  while (ptrIx){
  printf("point(%d,%d)", ptrIx->x, ptrIx->y);
  ptrIx = ptrIx->after;}
  printf("\n");
  Clear(&head);

  PrintList(&head);
  AddToHead(&head,2,2);
  PrintList(&head);
  AddToHead(&head,3,3);
  PrintList(&head);
  AddPosleZnach(&head,4,4,3,3);
  DelHead(&head);
  DelHead(&head);
  DelHead(&head);
  
  
  
  Тесты при помощи циклов:
  1. Автоматическое создание из пустого списка 15 голов:
    struct point *head = NULL;
     for (int i = 0; i < 15; i++){
         AddToHead(&head, i, i);}
   PrintList(&head);
 2. Автоматическое создание из пустого списка 15 хвостов:
    struct point *head = NULL;
     for (int i = 0; i < 15; i++){
         AddToTail(&head, i, i);}
   PrintList(&head);
 3. Автоматическое заполнение узлами списка (по порядку, ставя на позицию вперед):
   struct point *head = NULL;
     for (int i = 0; i < 15; i++){
         AddatKpos(&head, i, i,i);}

   PrintList(&head);

4. Автоматическое заполнение циклом узлами список (по порядку, ставя на позицию вперед) и удаление только четных номеров:
  struct point *head = NULL;
     for (int i = 0; i < 15; i++){
         AddatKpos(&head, i, i,i);}

  head = Find(head,0,0);
     for (int i = 0; i < 15; i++){
         DelatKpos(&head, i);}
  PrintList(&head);

5. Аналогичный вариант для удаления нечетных:
  head = Find(head,0,0);
     for (int i = 0; i < 15; i++){
         DelatKpos(&head, i);}
  PrintList(&head);

6. Полное удаление через k номер:
  head = Find(head,0,0);
     for (int i = 0; i < 15; i++){
         DelatKpos(&head, 0);}
  PrintList(&head);
  
7. Аналогичный вариант через функцию Clear:
  struct point *head = NULL;
     for (int i = 0; i < 15; i++){
         AddatKpos(&head, i, i,i);}

  Clear(&head);
  PrintList(&head);


Общие тесты:
  AddToHead(&head,10,11);
  AddPeredZnach(&head,15,15,10,11);
  DelPoZnach(&head,15,15);
  AddPosleZnach(&head,20,20,10,11);
  DelHead(&head);
Мы добавляем новую голову (10,11), перед ней добавляем новый узел(тк (10,11) новая голова, то (15,15) станет головой), удаляем то , что поставили , добавляем после (10,11) (20,20) и удаляем голову(которая была (10,11)). Ответ point(20,20)point(1,2)point(4,5)point(3,6) - верно!

2.AddToTail(&head,19,19);
  AddPosleZnach(&head,20,20,19,19);
  DelTail(&head);
  DelPoZnach(&head,3,6);
  DelPoZnach(&head,1,2);
  DelPoZnach(&head,19,19);
  DelHead(&head);
  Получаем пустой список - сделали удаление всего списка поэлементно, все верно!

3.AddToTail(&head,19,19);
  AddPosleZnach(&head,20,20,19,19);
  Clear(&head);
  Пример того, что список очищается одной функцией.
  
4.AddToHead(&head,2,2);
  AddToHead(&head,3,3);
  AddToHead(&head,4,4);
  AddatKpos(&head,5,5,2);
  AddPeredZnach(&head,8,8,5,5);
  Пример того, что из 1 элемента мы сделали список из 6.
  
5.AddToHead(&head,2,2);
  AddToHead(&head,3,3);
  AddToHead(&head,4,4);
  AddatKpos(&head,5,5,2);
  AddPeredZnach(&head,8,8,5,5);
  printf("\n");
  printf("---------");
  printf("%p",Find(head,4,4));
  printf("---------");
  printf("\n");
  Пример вывода адреса узла со значениями(4,4)
  
  
  
  Давайте рассмотрим граничные тесты:
  
  6. AddPeredZnach(&head,16,25,1,2); (если дан 1 узел, то новый  становится новой головой)
  7. AddPosleZnach(&head,25,16,1,2); (если  дан 1 узел , то новый становится новым хвостом)
  8. AddatKpos(&head,5,5,100); (если кол-во узлов меньше k, то он ставит узел в хвост)
  9. AddatKpos(&head,5,5,0); (если k = 0, становится новой головой)
  10. Clear(&head); (если всего 1 узел и мы очищаем полностью Clear , то список пустой)
  11-12 . DelHead(&head);DelTail(&head);  (аналогично для DelHead и DelTail);
