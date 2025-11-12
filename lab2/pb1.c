#include <stdio.h>
#include <string.h>

int pal(char *s)
{
    if(strlen(s)==1) return 1;
    else if(strlen(s)==2 && s[0]==s[1]) return 1;
    else if(s[0]!=s[strlen(s)-1]) return 0;
    else
    {
        s[strlen(s)-1]='\0';
        strcpy(s,s+1);
        return pal(s);
    }
}

int main()
{
    char s[20];
    scanf("%s",s);
    if(pal(s)==1) printf("Este palindrom");
    else printf("Nu este palindrom");
    return 0;
}