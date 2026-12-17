#include<stdio.h>
#include<stdlib.h>
typedef struct Student
{
int reg_no;
char name[50];
float marks[3];
float avg;
}stud;
void read(stud *p,int n)
{
int i;
for(i=0;i<n;i++)
{
printf("Enter USN and Name: \n");
scanf("%d%s",&p[i].reg_no,p[i].name);
printf("Enter marks of 3 subjects: \n");
scanf("%f%f%f",&p[i].marks[0],&p[i].marks[1],&p[i].marks[2]);
}
}
void calculate(stud *p,int n)
{
int i;
float total,low;
for(i=0;i<n;i++)
{
total=p[i].marks[0]+p[i].marks[1]+p[i].marks[2];
low= p[i].marks[0];
if(p[i].marks[1]<low)
low=p[i].marks[1];
if(p[i].marks[2]<low)
low=p[i].marks[2];
p[i].avg=(total-low)/2.0;
}
}
void display(stud *p,int n)
{
int i;
for(i=0;i<n;i++)
{
printf("Regestraion number: %d\nName: %s\nMarks: %.2f %.2f %.2f\nAverage: %.2f\n",p[i].reg_no,p[i].name,p[i].marks[0],p[i].marks[1],p[i].marks[2],p[i].avg);
}
}
int main()
{
stud *p;
int n,choice;
printf("Enter number of students: \n");
scanf("%d",&n);
p=(stud *)malloc(n*sizeof(stud));
printf("Menu:");
while(1)
{
printf("Enter your choice");
scanf("%d",&choice);
switch(choice)
{
case 1:read(p,n);break;
case 2:calculate(p,n);break;
case 3:display(p,n);break;
default:printf("Error \n");
}
}
free(p);
return 0;
}
