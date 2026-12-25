//#include <stdio.h>
//typedef struct student
//{
//	int num;
//	char name[10];
//	float score[3];
//}Student;
//Student *max(Student *s,int n)
//{
//	int i,j=0;
//	float a,b;
//	a=s[0].score[0]+s[0].score[1]+s[0].score[2];
//	for(i=1;i<n;i++)
//	{
//		b=s[i].score[0]+s[i].score[1]+s[i].score[2];
//		if(b>a)
//		{
//			a=b;
//			j=i;
//		}
//	}
//	return &s[j];
//}
//int main()
//{
//	Student s[100],*p;
//	int n,i;
//	scanf("%d",&n);
//	for(i=0;i<n;i++)
//		scanf("%d%9s%f%f%f",&s[i].num,s[i].name,&s[i].score[0],&s[i].score[1],&s[i].score[2]);
//	p=max(s,n);
//	printf("%d %s %.2f",p->num,p->name,p->score[0]+p->score[1]+p->score[2]);
//	return 0;
//}