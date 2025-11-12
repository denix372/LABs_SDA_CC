#include <stdio.h>
#include <string.h>

int pal(char *s, int a, int b)
{
    if(a>=b) return 1;
    else 
    {
        if(s[a]!=s[b]) return 0;
        return pal(s,a+1,b-1);
    }
}

int main()
{
    char s[100];
    int a,b;
    scanf("%s",s);
    scanf("%d%d",&a,&b);
    if(pal(s,a,b)==1) printf("Palindrom");
    else printf("Nu este Palindrom");
    return 0;
}