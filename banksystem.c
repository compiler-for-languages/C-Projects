//SKG's BANKING SYSTEM
#include <stdio.h>
#include <stdlib.h>//for rand()
#include <time.h> //to give current time for pass
#include <string.h>
#include <unistd.h>
struct new_customer_data
{
    char name[40];
    char gen;
    char addr[100];
    char mno[20];
    int pass;
    int dep;
}cust;
struct read_save
{
    char name[40];
    char mno[20];
    int pass;
    int dep;
}saver[25];

void newcust();
void oldcust();



int main()
{
printf("\t\t\tWe are glad that you're here");
printf("\n\t\t\tWELCOME TO SKG's BANKING SERVICES\n");
printf("To create a new account in SECURE KEY GROUP financial services[SKG]\npress N\nfor deposits and withdrawals press S\n");
char ch;
scanf(" %c",&ch);

switch(ch)
{
    case'N':newcust();
    break;
    case 'S': oldcust();
    break;
}
return 0;
}

void newcust()
{
printf("Please enter your name\n");
getchar();
fgets(cust.name,40,stdin);
cust.name[strcspn(cust.name,"\n")]='\0';
printf("Please enter your gender M or F\n");
scanf(" %c",&cust.gen);
getchar();
printf("Enter address with pincode\n");
fgets(cust.addr,100,stdin);
printf("Enter mobile no.\n");
scanf("%s",cust.mno);
srand(time(0));
int passw=rand()%10000;
printf("SUCCESSFUL,\t the below displayed is your pin to login, so please re-enter it again for verification purposes\n");
printf("\t\t\t\t%d\n",passw);
scanf("%d",&cust.pass);
printf("Enter the amount you want to deposit\n");
scanf("%d",&cust.dep);
FILE *fptr;
fptr=fopen("BANK_ACC_HOLDERS","a");
fprintf(fptr,"NAME  %s\nM.NO. %s\nPASS %d\nDEPOSIT %d\n",cust.name,cust.mno,cust.pass,cust.dep);
fclose(fptr);
}

//for old customer deposit and withdrawal
void oldcust()
{
printf("\t\t\tWelcome back dear customer\n");
printf("Please enter your pin to login\n");
int entpin;
scanf("%d",&entpin);
FILE *optr;
optr=fopen("BANK_ACC_HOLDERS","r");
int i;
char buffer[40];
//collecting all details from new customers list
for(i=0;1;i=i+1)
{fscanf(optr,"%s",buffer);
fgets(saver[i].name,40,optr);
saver[i].name[strcspn(saver[i].name,"\n")]='\0';
fscanf(optr,"%*s%s",saver[i].mno);   //%*s skips a string that is not useful
fscanf(optr,"%*s%d",&saver[i].pass);
fscanf(optr,"%*s%d",&saver[i].dep);
if(feof(optr))
break;
}
int size=i,flag=0;
//checking for correct pin
for(i=0;i<size;i=i+1)
{
if(entpin==saver[i].pass)
{
flag=1;
break;
}
}
if(flag==1)
{
printf("NAME-%s\nM.No.-%s\nBalance-%d\n",saver[i].name,saver[i].mno,saver[i].dep);
printf("To withdraw press 1 or to deposit press 2\n");
int x;
scanf("%d",&x);
int bal;
int with;
int depo;
if(x==1)
{
    printf("Enter amount to WITHDRAW\n");
    
    scanf("%d",&with);
    if(with<=saver[i].dep)
    {bal=saver[i].dep-with;
        printf("$UCCESSFUL, your current balance is %d\n",bal);
    }
    else{
        printf("insufficient balance!!!!SORRY you will be logged out..\n");
        oldcust();
}
}
else if(x==2)
{printf("Enter amount to deposit\n");


scanf("%d",&depo);
bal=saver[i].dep+depo;
printf("$UCCESSFUL,your current balance is %d\n",bal);
}

//obtaining current time and date for printing receipt
time_t curtime;
time(&curtime);
struct tm *ptr=localtime(&curtime);
int h,s,mi,d,mo,y;
h=ptr->tm_hour;
s=ptr->tm_sec;
mi=ptr->tm_min;
d=ptr->tm_mday;
mo=ptr->tm_mon+1;//coz, starts from 0
y=ptr->tm_year+1900;//coz since 1900, counting, so add 1900, for exact year

//printing receipt

char msg[30]={"RECEIPT IS BEING GENERATED"};
int yy;
for (yy= 0;yy<strlen(msg);yy++)
{
sleep(1);
printf("%c",msg[yy]);
}
char act[10];
int pri=0;
if(x==1)
{strcpy(act,"WITHDRAWN");
pri=with;
}
else
{
strcpy(act,"DEPOSITED");
pri=depo;
}

printf("\n");
printf("------------------------------------------------------------------------------\n");
printf("----------------------------SKG FINANCIAL SERVICES----------------------------\n");
printf("%-30s%-10s%-10s%-10s%-10s\n","NAME",act,"BALANCE","TIME","DATE");
printf("%-30s%-10d%-10d%d:%d\t\t%d/%d/%d\n",saver[i].name,pri,bal,h,mi,d,mo,y);
printf("------------------------------------------------------------------------------\n");
//receipt printing completed

// background --updating current balance of the current customer
saver[i].dep = bal;

fclose(optr);
optr=fopen("BANK_ACC_HOLDERS","w");
for(i=0;i<size;i=i+1)
{
    fprintf(optr,"NAME  %s\nM.NO. %s\nPASS %d\nDEPOSIT %d\n",saver[i].name,saver[i].mno,saver[i].pass,saver[i].dep);
}
}
else {
    printf("!! Wrong pin entered !!\n");
oldcust();
}
}