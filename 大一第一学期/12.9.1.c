//#define _CRT_SECURE_NO_WARNINGS
//#include<stdio.h>
//#include<string.h>
//#include<stdlib.h>
//struct node
//{
//	int data;
//	struct node* next;
//};
//void del(struct node* L, int x)
//{
//	struct node* k = L;
//	struct node* j;
//	j = k;
//	k = k->next;
//	while (k != NULL)
//	{
//		if (k->data == x)
//		{
//			j->next = k->next;
//			free(k);
//			break;
//		}
//		j = k;
//		k = k->next;
//	}
//}
//int main()
//{
//	struct node* L;
//	L = (struct node*)malloc(sizeof(struct node));
//	L->next = NULL;
//	struct node* p, * q;
//	int n, x;
//	scanf("%d", &n);
//	for (int i = 0; i < n; i++)
//	{
//		p = (struct node*)malloc(sizeof(struct node));
//		scanf("%d", &p->data);
//		p->next = NULL;
//		q = L;
//		while (q->next != NULL)
//			q = q->next;
//		q->next = p;
//	}
//	scanf("%d", &x);
//	del(L, x);
//	p = L->next;
//	while (p != NULL)
//	{
//		printf("%d ", p->data);
//		p = p->next;
//	}
//	return 0;
//}