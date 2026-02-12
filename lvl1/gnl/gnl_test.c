//just a normal gnl
#include "gnl_test.h"
#include <unistd.h>
#include <stdlib.h>

char *get_next_line(int fd)
{
    static char b[BUFFER_SIZE + 1];
    static int i = 0;
    static int bytes = 0;
    int len = 0;
    char *line = malloc(1);

    if (fd < 0 || !line || BUFFER_SIZE <= 0)
    {
        free(line);
        return NULL;
    }

    line[0] = '\0';
    while (1)
    {
        if (i >= bytes)
        {
            bytes = read(fd, b, BUFFER_SIZE);
            if (bytes == 0)
            {
                if (!line || !(*line))
                {
                    free(line);
                    return NULL;
                }
                return line;
            }
            if (bytes == -1)                              
            {
                free(line);
                return NULL;
            }
            i = 0;
        }

        char *tmp = malloc(len + 2);
        if (!tmp)
        {
            free(line);
            return NULL;
        }

        int j = 0;
        while (j < len)
        {
            tmp[j] = line[j];
            j++;
        }

        tmp[len] = b[i];//din buffer
        tmp[len + 1] = '\0';
        len++;
        i++;
        free(line);
        line = tmp;

        if (tmp[len - 1] == '\n')
            return line;
    }
}

#include <fcntl.h>
#include <stdio.h>

int main()
{
    int fd = open("test.txt", O_RDONLY);
    char *line = NULL;

    while ((line = get_next_line(fd)))
    {
        printf("%s", line);
        free(line);
    }
    return 0;
}
