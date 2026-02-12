#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void print(int *arr, int *use, int n)
{
    int i = 0;
    int first = 1;

    while (i < n)
    {
        if (use[i])
        {
            if (!first)
                printf(" ");
            printf("%d", arr[i]);
            first = 0;
        }
        i++;
    }
    printf("\n");
}

void solve(int *arr, int *use, int n, int indx, int sum, int target)
{

    if (indx == n)
    {
        if (sum == target)
            print(arr, use, n);
        return;
    }

    use[indx] = 1;
    solve(arr, use, n, indx + 1, sum + arr[indx], target);

    use[indx] = 0;
    solve(arr, use, n, indx + 1, sum, target);
}


int main(int argc, char **argv)
{
    if (argc < 2)
        return 0;
    int n = argc - 2;
    int *arr = malloc(sizeof(int) * n);
    int *use = calloc(n, sizeof(int));
    int target = atoi(argv[1]);
    int i = 0;

    if (!arr || !use)
        return 1;

    while (i < n)
    {
        arr[i] = atoi(argv[i + 2]);
        i++;
    }

    solve(arr, use, n, 0, 0, target);
    
    free(arr);
    free(use);
    return 1;
}