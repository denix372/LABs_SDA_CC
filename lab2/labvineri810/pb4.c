#include <stdio.h>
#include <string.h>

int nrvoc(char *s, int st, int dr)
{
    if(st == dr)
    {
        if( strchr("aeiouAEIOU",s[st]))
            return 1;
        else return 0;
    }
    int mij= (st+ dr)/2;
    return nrvoc(s, st, mij) +  nrvoc(s, mij+1, dr);
}

int main()
{
    char s[100];
    scanf("%s",s);
    printf("%d\n",nrvoc(s,0, strlen(s)-1));
    return 0;
}