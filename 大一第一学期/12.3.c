//#define _CRT_SECURE_NO_WARNINGS
//#include<stdio.h>
//#include<stdlib.h>
//#include<string.h>
//#define LEN 6
//typedef struct student 
//{
//	char name[LEN];
//	int age;
//	float score;
//	struct student* next;
//}st;
////int n;
//st* creat()
//{
//	st* p = (st*)malloc(sizeof(st));
//	st* head, * p1, * p2;
//	head = NULL;
//	p1 = p2 = p;
//	scanf("%s %d %f", p1->name, &p1->age, &p1->score);
//	while (strcmp(p1->name, "0") != 0)
//	{
//		if (head == NULL)
//			head = p1;
//		else
//			p2->next = p1;
//		p2 = p1;
//		p1= (st*)malloc(sizeof(st));
//		scanf("%s %d %f", p1->name, &p1->age, &p1->score);
//	}
//	p2->next = NULL;
//	return head;
//}
//int main()
//{
//	st* pt = creat();
//	st* pl = pt;
//	while (pt != NULL)
//	{
//		printf("%s %d %.2f\n", pt->name, pt->age, pt->score);
//		pt = pt->next;
//	}
//	while (pl != NULL)
//	{
//		st* temp = pl;
//		pl = pl->next;
//		free(temp);
//	}
//	return 0;
//}
