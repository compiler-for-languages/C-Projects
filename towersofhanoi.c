//SKG's Towers of Hanoi program, with background working
#include <stdio.h>
void Towers(int,char,char,char);
main()
{
    int n;
printf("Enter the number of disks\n");
scanf("%d",&n);
char a='A',b='B',c='C';
Towers(n,a,b,c);//call1
}

void Towers(int n, char a, char b, char c)
{
if(n==1)
{
    printf("Move disc%d from %c to %c\n",1,a,c);
return;//if called within the funcn it'll return back immediately after funcn
}
Towers(n-1,a,c,b);//n-1 discs from a to b//call2
printf("Move disc%d from %c to %c\n",n,a,c);//the nth disc is transferred directly to destination
Towers(n-1,b,a,c); //n-1 discs from b to c//call3
}