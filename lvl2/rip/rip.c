#include <unistd.h>
#include <stdio.h>

/*
** Verifică dacă un șir de paranteze este corect echilibrat
** Returnează 1 dacă este corect, 0 dacă nu
*/
int is_valid(char *s)
{
    int i = 0;
    int open = 0;

    while (s[i])
    {
        if (s[i] == '(')
            open++;
        else if (s[i] == ')')
        {
            if (open > 0)
                open--;
            else
                return 0;
        }
        i++;
    }
    return (open == 0);
}

/*
** Calculează numărul MINIM de paranteze care trebuie eliminate
*/
int need_remove(char *s)
{
    int i = 0;
    int open = 0;
    int close = 0;

    while (s[i])
    {
        if (s[i] == '(')
            open++;
        else if (s[i] == ')')
        {
            if (open > 0)
                open--;
            else
                close++;
        }
        i++;
    }
    return (open + close);
}

/*
** Generează recursiv toate soluțiile posibile
** s     → șirul
** pos   → poziția de la care continuăm
** fixed → câte paranteze am eliminat până acum
** must  → câte trebuie eliminate în total
*/
void solve(char *s, int pos, int fixed, int must)
{
    int i;
    char tmp;

    if (fixed == must)
    {
        if (is_valid(s))
            puts(s);
        return;
    }

    i = pos;
    while (s[i])
    {
        if (s[i] == '(' || s[i] == ')')
        {
            tmp = s[i];
            s[i] = ' ';
            solve(s, i + 1, fixed + 1, must);
            s[i] = tmp;
        }
        i++;
    }
}

/*
** Program principal
*/
int main(int ac, char **av)
{
    if (ac != 2)
        return 0;

    solve(av[1], 0, 0, need_remove(av[1]));
    return 0;
}
