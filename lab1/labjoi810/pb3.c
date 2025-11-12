#include <stdio.h>
#include <string.h>

int voc(char *s)
{
    if(s[0]=='\0') return 0;
    else if( strchr("aeiouAEIOU",s[0])) 
            return 1+ voc(s+1);
    else return voc(s+1);
}

int main()
{
    char s[100];
    fgets(s,100,stdin);
    printf("%d\n",voc(s));
    return 0;
}