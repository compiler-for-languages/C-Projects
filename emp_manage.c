//SKG's employee management system
//BUILT IN PIECES, Works in units
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct employee
{
    char name[50];
    int age;
    int salary;
    char id[20];

}emp,temp[20];

void add();
void delete();
void modify();
void display();
void salaris();
main()
{
    int choice;

    while(1)
    {
        printf("\nEnter 1: To add a new record\n2:delete a record\n3:Modify a record\n4:View all records\n5:To issue salary\n6:exit\n");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:add();
            break;
            case 2:delete();
            break;
           case 3:modify();
            break;
            case 4:display();
            break;
            case 5:salaris();
            break;
            case 6:
            printf("Thank you\n");
            exit(0);
            break;
            default:printf("Invalid option\n");
        }
        }
}

void add()
{
    printf("Enter Name:");
    scanf("%s",emp.name);
    printf("Age:");
    scanf("%d",&emp.age);
    printf("Salary:");
    scanf("%d",&emp.salary);
    printf("ID:");
    scanf("%s",emp.id);

    FILE *fptr;
    fptr=fopen("emplo.txt","a");

    fprintf(fptr,"%-30s%-5d%-10d%s\n",emp.name,emp.age,emp.salary,emp.id);
fclose(fptr);
}

void delete()
{
    char saver[40];
    printf("Enter correct name of the employee\n");
    scanf("%s",saver);
FILE *fptr;
fptr=fopen("emplo.txt","r");
int i,x;
for(i=0;1;i++)
{
    fscanf(fptr,"%s%d%d%s",temp[i].name,&temp[i].age,&temp[i].salary,temp[i].id);
    if(feof(fptr))
    break;
}

int c=0,flag=0;
x=i;
for(i=0;i<x;i++)//i<x because if two records then i also 2, bcoz feof is trure after it tries to read beyond existing dat, after finishing existing data
{
if(strcmp(saver,temp[i].name)==0)
{
    flag=i;
    c=1;
    break;
}
}
fclose(fptr);
//after fclose fptr and that old file has no connection, we can use to open new file
 //no need to declare again and again
if(c==1)
{fptr=fopen("emplo.txt","w");


for(i=0;i<x;i++)
{if(i!=flag)
    fprintf(fptr,"%-30s%-5d%-10d%s\n",temp[i].name,temp[i].age,temp[i].salary,temp[i].id);

}

printf("Requested record has been deleted\n");
fclose(fptr);
}
else
{
    printf("Entered name doesn't exist\n");
}

}


void modify()
{
  FILE *fptr;
fptr=fopen("emplo.txt","r");
int i,x;
for(i=0;1;i++)
{
    fscanf(fptr,"%s%d%d%s",temp[i].name,&temp[i].age,&temp[i].salary,temp[i].id);
    if(feof(fptr))
    break;
}
fclose(fptr);
char mo[30];
printf("Enter name of the employee whose data is to be modified\n");
scanf("%s",mo);

x=i;
int flag=0,c=0;

for(i=0;i<x;i++)
{
    if(strcmp(mo,temp[i].name)==0)
    {flag=1;
c=i;
break;
    }
}

if(flag==1)
{
printf("Employee %s found , please enter new details\n",mo);

printf("Enter Name:");
    scanf("%s",temp[c].name);
    printf("Age:");
    scanf("%d",&temp[c].age);
    printf("Salary:");
    scanf("%d",&temp[c].salary);
    printf("ID:");
    scanf("%s",temp[c].id);

//filling back new details

fptr=fopen("emplo.txt","w");

for(i=0;i<x;i++)
{
    fprintf(fptr,"%-30s%-5d%-10d%s\n",temp[i].name,temp[i].age,temp[i].salary,temp[i].id);

}

fclose(fptr);

}

else
{
    printf("Details not found\n");
}

}

void display()
{
FILE *fptr;
fptr=fopen("emplo.txt","r");
int i,x;
    for(i=0;1;i++)
{
    fscanf(fptr,"%s%d%d%s",temp[i].name,&temp[i].age,&temp[i].salary,temp[i].id);
    if(feof(fptr))
    break;
}
x=i;
printf("\n%-5s%-30s%-5s%-10s%s\n","Sl.no.","Name","Age","Salary","ID");
for(i=0;i<x;i++)
{
    printf("%-5d%-30s%-5d%-10d%s\n",i+1,temp[i].name,temp[i].age,temp[i].salary,temp[i].id);
}

}

void salaris()
{
    FILE *fptr;
fptr=fopen("emplo.txt","r");//opened records file for reading employee details
   
    FILE *fptr1;
    fptr1=fopen("SALARY.txt","a");
printf("Enter today's exact date only\n");
int date,i;
scanf("%d",&date);
if((date==30)||(date==31))

{
     for(i=0;1;i++)
{
    fscanf(fptr,"%s%d%d%s",temp[i].name,&temp[i].age,&temp[i].salary,temp[i].id);
    if(feof(fptr))
    break;
}//scanned up to date details from file
int x=i;//limit for loop
    for(i=0;i<x;i++)
{
    printf("\n%d.%s",i+1,temp[i].name);
}
int choice;
printf("\nEnter the above displayed sl.no. of the employee\n");
scanf("%d",&choice);
int flag=0;
for(i=0;i<x;i++)
{
    if(i+1==choice)
    {
flag=1;
break;}
}
if(flag==1)
{fprintf(fptr1,"%s\t%d\n",temp[i].name,temp[i].salary);
printf("Salary issued\n");
}
else
{
    printf("Wrong serial no. entered");
    
}





}

else
{
    printf("The company guidelines say that salary can only be issued during month-end\n");
}
fclose(fptr);
fclose(fptr1);
}