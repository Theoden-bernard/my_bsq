#include <include.h>

/*
** Short description : Read the first two lines of the file to fill raw (number of lines),
** lentgh (length of a map line, '\n' included) and size (raw * lentgh).
**
** @param : stat_file the struct to fill, file_name must already be set
** @return : stat_file, 0 if the file can't be opened
*/
t_file_bsq* init_struct_size(t_file_bsq* stat_file)
{
    int fd = open_file(stat_file->file_name, O_RDONLY );

    if (fd == -1)
    {
        return 0;
    }
    
    char buff[4096];
    char c = 0;
    int index = 0;

    my_memeset(buff, 0, 4096);

    while (c != 10)
    {
        read(fd, &c, 1);
        buff[index] = c;
        index += 1;
    }
    
    stat_file->raw = my_atoi(buff);
    my_memeset(buff, 0, 4096);

    index = 0;
    c = 0;

    while (c != 10)
    {
        read(fd, &c, 1);
        buff[index] = c;
        index += 1;
    }

    stat_file->lentgh = index;
    stat_file->size = stat_file->raw * stat_file->lentgh;
    
    close(fd);

    return stat_file;
}

/*
** Short description : Skip the first line of the file (the number of lines),
** so the next read starts at the beginning of the map.
**
** @param : fd the file descriptor of the opened map file
** @return : nothing
*/
void past_intro_seed(int fd)
{
    char c = 0;

    while (c != 10)
    {
        read(fd, &c, 1);
    }
}

/*
** Short description : Check that the map only contains '.', 'o' and '\n',
** and that every line has the same length. Print an error if not.
**
** @param : seed the map (without the first line of the file)
** @param : stat_file the struct holding lentgh
** @return : 1 if the seed is valid, -1 if not
*/
int seed_valid(char* seed, t_file_bsq* stat_file)
{
    int index = 0;
    int back = 0;

    while (index < my_strlen(seed))
    {
        if (seed[index] != '.' && seed[index] != 'o' && seed[index]  != 10)
        {
            write(2, "[ERROR]: Seed not valid [charactere]\n", my_strlen("[ERROR]: Seed not valid [charactere]\n"));
            return -1;
        }
        
        back += 1;

        if (seed[index] == 10)
        {
            if (stat_file->lentgh != back)
            {
                write(2, "[ERROR]: Seed not valid [lenth]\n", my_strlen("[ERROR]: Seed not valid [lenth]\n"));
                return -1;
            }
            back = 0;
        }
        
        index += 1;
    }
    
    return 1;
}

/*
** Short description : (work in progress) Fill an int array where each cell holds the size
** of the biggest square whose bottom-right corner is that cell, to find the biggest square.
**
** @param : seed the map (without the first line of the file)
** @param : stat_file the struct holding raw, lentgh and size
** @return : for now always 0
*/
int* where_square(char* seed, t_file_bsq* stat_file)
{
    int* map = malloc(sizeof(*map) * (stat_file->size - stat_file->raw));
    int index = 0;
    int raw = 0;
    int col = 0;

    while (index != my_strlen(seed))
    {
        if (seed[index] == 'o'){
            map[(raw * (stat_file->lentgh - 1) + col)] = 0;
        }

        if ((raw == 0 || col == 0) && seed[index] != 'o'){
            map[(raw * (stat_file->lentgh - 1) + col)] = 1;
        }

        col += 1;
        index += 1;
    }
    
    (void)stat_file;

    return 0;
}

/*
** Short description : Main logic of the program: get the map size, copy the map
** into a string and check that it is valid.
**
** @param : file the path of the map file
** @return : 0 on success, 1 or -1 on error
*/
int my_bsq(char* file)
{
    t_file_bsq* stat_file = malloc(sizeof(*stat_file) * 1);
    if (stat_file == NULL) return 1;
    stat_file->file_name = file;
    init_struct_size(stat_file);

    int fd = open_file(stat_file->file_name, O_RDONLY );

    if (fd == -1)
    {
        return -1;
    }
    
    char* seed = my_malloc(sizeof(*seed) * (stat_file->size + 1));
    past_intro_seed(fd);
    read(fd, seed, stat_file->size);

    if (seed_valid(seed, stat_file) == -1)
    {
        return -1;
    }

    close(fd);
    free(seed);
    free(stat_file);

    return 0;
}