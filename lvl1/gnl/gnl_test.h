#ifndef GNL_FIXED_H
# define GNL_FIXED_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif


# include <unistd.h>
# include <stdlib.h>

// --- Main function ---
char    *get_next_line(int fd);


#endif