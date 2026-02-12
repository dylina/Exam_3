#define _GNU_SOURCE

#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define BUFFER_SIZE 4096

int main(int argc, char **argv)
{
    if (argc != 2 || *argv[1] == '\0')
        return (1);
    
    char *data = NULL;
    char *needle = argv[1];
    size_t nlen = strlen(needle);
    size_t total = 0;
    char buf[BUFFER_SIZE];
    ssize_t r;
    while ((r = read(0, buf, BUFFER_SIZE)) > 0)
    {
        char *tmp = realloc(data, total + r);
        if (!tmp)
        {
            perror("Error");
            free(data);
            return (1);
        }
        data = tmp;
        memmove(data + total, buf, r);
        total += r;
    }
    if (r < 0)
    {
        perror("Error");
        free(data);
        return (1);
    }
    size_t i = 0;
    while (i < total)
    {
        char *m = memmem(data + i, total - i, needle, nlen);
        if (!m)
        {
            write(1, data + i, total - i);
            break ;
        }
        write(1, data + i, m - (data + i));
        size_t j = 0;
        while (j < nlen)
        {
            write(1, "*", 1);
            j++;
        }
        i = (m - data) + nlen;
    }
    free(data);
    return (0);
}