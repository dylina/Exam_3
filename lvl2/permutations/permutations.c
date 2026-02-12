
#include <unistd.h>
#include <stdio.h>

void   swap(char *a, char *b)
{
    char tmp;

    tmp = *a;
    *a = *b;
    *b = tmp;
}

void sort(char *s)
{
    int i = 0;
    int j;

    while (s[i])
    {
        j = i + 1;
        while (s[j])
        {
            if (s[i] > s[j])
                swap(&s[i], &s[j]);
            j++;
        }
        i++;
    }
}

int permutations(char *s, int n)
{
    int i = n - 2;
    int j;

    while (i >= 0 && s[i] > s[i + 1])
        i--;
    if (i < 0)
        return 0;
    j = n - 1;
    while (s[j] < s[i])
        j--;
    swap(&s[i], &s[j]);

    int a = i + 1;
    int b = n - 1;
    while (a < b)
    {
        swap(&s[a], &s[b]);
        a++;
        b--;
    }
    return 1;
}


int main(int argc, char **argv)
{
    if (argc != 2)
        return 1;

    char *s = argv[1];
    int n = 0;
    while (s[n])
        n++;
    
    sort(s);
    puts(s);

    while (permutations(s, n))
        puts(s);

    return 0;
}