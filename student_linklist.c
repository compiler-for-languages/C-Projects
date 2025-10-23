//SKG's student search program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct node
{
char name[30];
char usn[20];
int sem;
struct node *link;

};
typedef struct node N;
void insert(N**,char[],char[],int);
N* getnode();
char* delete(N**,char[]);
void display(N* first);
main()
{
N* first=NULL;
int choice;
char sname[30],susn[20];
int ssem;
char *ptr;
while(1)
{printf("Enter 1:insert student record\n2:delete student record\n3:display\n4:exit\n");
scanf("%d",&choice);
switch(choice)
{
case 1:

printf("Enter name usn semester\n");
scanf("%s%s%d",sname,susn,&ssem);
insert(&first,sname,susn,ssem);
break;
case 2:
printf("Enter name to delete records\n");
scanf("%s",sname);
ptr=delete(&first,sname);//saves address
if(strcmp(ptr,"empty")==0)
printf("No student records found\n");
else
{
printf("%s's records are deleted\n",ptr);
}
break;
case 3:display(first);
break;
case 4:exit(0);
break;
default:printf("invalid choice");
break;
}

}

}

N* getnode()
{
N* give;
give=(N*)malloc(sizeof(N));
if(give==NULL)
{printf("Memory allocation failed\n");
exit(1);//emergency exit
}

return give;
}



void insert(N** first, char *sname, char susn[], int ssem)
{
N* temp=getnode();
strcpy(temp->name,sname);
strcpy(temp->usn,susn);
temp->sem=ssem;
temp->link=NULL;

if(*first==NULL)
{
*first=temp;

}

else if((*first)->link==NULL)
{

if(strcmp((*first)->usn,temp->usn)>0)
{
temp->link=*first;
*first=temp;
}
else
{
(*first)->link=temp;
}

}


else
{
//2 or more than 2
N *prev,*curr=*first;
int flag=0;
while(curr->link!=NULL)
{prev=curr;
curr=curr->link;
if(strcmp(prev->usn,temp->usn)<0 && (strcmp(curr->usn,temp->usn)>0 ))
{
flag=1;
prev->link=temp;
temp->link=curr;
break;
}
}

if(flag==0) //means usn is so big or small that it comes at first or last
{
if(strcmp((*first)->usn,temp->usn)>0)
{
temp->link=*first;
*first=temp;
//insert 1st place
}
else
{
curr->link=temp;//curr after traversal is at last
}
}}
printf("%s's details recorded\n",temp->name);

}


char* delete(N** first, char* sname)
{
if(*first==NULL)
return "empty";


char *tptr;
if(strcmp(sname,(*first)->name)==0)
{

tptr=(*first)->name;
*first=(*first)->link;

return tptr;
}

int flag=0;

N* curr=*first;
N* prev=NULL;

while(curr->link!=NULL)
{prev=curr;
curr=curr->link;
if(strcmp(curr->name,sname)==0)//works for 2 elements and more
{

prev->link=curr->link;//if last element is choice then as curr->link is null, does prev=NULL
tptr=curr->name;
flag=1;
break;
}

}
if(flag==0)
{printf("Key element not found\n");
return "empty";
}
return tptr;
}

void display(N* first)
{
if(first==NULL)
{
printf("No student in the list\n");
return;}
N* curr=first;
while(curr!=NULL)
{
printf("Name:%s\nUSN:%s\nSEM:%d\n\n",curr->name,curr->usn,curr->sem);
curr=curr->link;
//even last element
}


