#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct stu
{
	int id;
	char name[50];
	struct stu*next;
} stu;
stu*createlist(void)
{
	int id;
	stu*head,*tail,*p;
	head=(stu*)malloc(sizeof(stu));
	head->next=NULL;
	tail=head;
	scanf("%d",&id);
	while(id!=0)
	{
		p=(stu*)malloc(sizeof(stu));
		p->id=id;
		scanf("%49s",p->name);
		p->next=NULL;
		tail->next=p;
		tail=p;
		scanf("%d",&id);
	}
	return head;
}
void findstudent(stu*head,char*name)
{
	int found=0;
	stu*p=head->next;
	while(p!=NULL)
	{
		if(strcmp(p->name,name)==0)
		{
			printf("%d %s\n",p->id,p->name);
			found=1;
		}
		p=p->next;
	}
	if(found==0)
		printf("NotFound\n");
}
int main(void)
{
	char name[50];
	stu*head=createlist();
	scanf("%49s",name);
	findstudent(head,name);
	return 0;
}