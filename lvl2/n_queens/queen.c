#include <unistd.h>
#include <stdlib.h>

//scrie nr
void    putnbr(int nb)
{
    char c;
    if (nb >= 10)
        putnbr(nb / 10);
    c = nb % 10 + '0';
    write(1, &c, 1);
}


//afiseaza o solutie
void print_solution(int *board, int n)
{
    int i = 0;
    while (i < n)//n este indexul 
    {
        if (i > 0)
            write(1, " ", 1);
        putnbr(board[i]);
        i++;
    }
    write(1, "\n", 1);
}

//verifica daca este sigur sa punem regina pe pozitia (c. r);
int is_safe(int *board, int col, int row)
{
    int i = 0;

    while (i < col)
    {
        if (board[i] == row ||
            board[i] - i == row - col ||
            board[i] + i == row + col)
            return (0);
        i++;
    }
    return (1);
}

//rezolva problema recursiv
void    solve(int *board, int col, int n)
{
    int row = 0;
    if (col == n)
    {
        print_solution(board, n);
        return;
    }
    while (row < n)
    {
        if (is_safe(board, col, row))
        {
            board[col] = row;
            solve(board, col + 1, n);
        }
        row++;
    }
}

int main(int argc, char **argv)
{
    int n;
    if (argc != 2)
        return 1;
    n = atoi(argv[1]);
    if (n <= 0)
        return (1);
    int board[n];
    solve(board, 0, n);
    return 0;
}