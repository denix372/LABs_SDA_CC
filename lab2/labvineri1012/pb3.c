#include <stdio.h>
#include <string.h>

int secventa(char *s, char *subs, int st, int dr, int indx)
{
    if(indx ==  strlen(subs))
        return 1;

    if( st > dr)
        return 0;

    if( s[ st] == subs[ indx])
        return secventa(s,subs, st+1, dr, indx+1);

    int mij= (st + dr)/2;

    return secventa(s,subs, st+1, dr, indx);
}

int main()
{
    char s1[100], s2[100];
    scanf("%s%s", s1,s2);
    printf("%d\n", secventa(s1, s2, 0, strlen(s1)-1, 0) );
    return 0;
}