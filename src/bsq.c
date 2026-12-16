#include <include.h>

/*
** Short description : Read the first two lines of the file to fill raw (number of lines),
** lentgh (length of a map line, '\n' included) and size (raw * lentgh).
**
** @param : stat_file the struct to fill, file_name must already be set
** @return : stat_file, 0 if the file can't be opened or stops before the end of the second line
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

    while (c != '\n')
    {
        if (read(fd, &c, 1) != 1)
        {
            close(fd);
            return 0;
        }
        
        buff[index] = c;
        index += 1;
    }
    
    stat_file->raw = my_atoi(buff);

    if (stat_file->raw == 0)
    {
        close(fd);
        return 0;
    }

    index = 0;
    c = 0;

    while (c != '\n')
    {
        if (read(fd, &c, 1) != 1)
        {
            close(fd);
            return 0;
        }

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

    while (c != '\n')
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
    int size_seed = my_strlen(seed);

    while (index < size_seed)
    {
        if (seed[index] != '.' && seed[index] != 'o' && seed[index]  != '\n')
        {
            write(2, "[ERROR]: Seed not valid [charactere]\n", my_strlen("[ERROR]: Seed not valid [charactere]\n"));
            return -1;
        }
        
        back += 1;

        if (seed[index] == '\n')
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
** Short description : Print the map on the standard output.
**
** @param : seed the map (without the first line of the file)
** @return : always 0
*/
int print_map(char* seed)
{
    for (size_t i = 0; seed[i] != '\0'; i++)
    {
        printf("%c", seed[i]);
    }
    
    return 0;
}

/*
** Short description : Find the biggest value of seed_int (the first one if there are several),
** then draw the matching square in seed with 'x', from its bottom-right corner.
**
** @param : seed_int the int array filled by where_square
** @param : seed the map to draw in (without the first line of the file)
** @param : stat_file the struct holding lentgh and size
** @return : 1 if a square is drawn, 0 if the map has no empty cell
*/
int print_square(int* seed_int, char* seed, t_file_bsq* stat_file)
{
    t_map_square* stat_map = malloc(sizeof(*stat_map));
    
    stat_map->greatest_nbr = 0;
    stat_map->tmp = 0;
    stat_map->col_pose = 0;
    stat_map->raw_pose = 0;

    int col = 0;
    int raw = 0;

    for (int i = 0; i < stat_file->size; i++)
    {
        if (col == stat_file->lentgh)
        {
            raw += 1;
            col = 0;
        }
        
        if (seed_int[(raw * stat_file->lentgh) + col] > stat_map->greatest_nbr)
        {
            stat_map->greatest_nbr = seed_int[(raw * stat_file->lentgh) + col];
            stat_map->tmp = seed_int[(raw * stat_file->lentgh) + col];
            stat_map->col_pose = col;
            stat_map->raw_pose = raw;
        }

        col += 1;
    }

    if (stat_map->tmp != 0)
    {
        stat_map->tmp -= 1;
    }
    else
    {
        free(stat_map);
        return 0;
    }
    
    col = stat_map->col_pose;
    raw = stat_map->raw_pose;
    seed[(raw * stat_file->lentgh) + col] = 'x';

    int tmp_raw = 0;
    int tmp_col = 0;

    while (stat_map->tmp != 0)
    {
        raw -= 1;
        col -= 1;

        seed[(raw * stat_file->lentgh) + col] = 'x';
        tmp_col = col;
        tmp_raw = raw;
        while (raw < stat_map->raw_pose)
        {
            raw += 1;
            seed[(raw * stat_file->lentgh) + col] = 'x';
        }

        raw = tmp_raw;
        
        while (col < stat_map->col_pose)
        {
            col += 1;
            seed[(raw * stat_file->lentgh) + col] = 'x';
        }
    
        col = tmp_col;
        
        stat_map->tmp -= 1;
    }
    
    free(stat_map);
    return 1;
}

/*
** Short description : Find the smallest of three numbers.
**
** @param : up the value of the cell above
** @param : diagonal the value of the cell above on the left
** @param : left the value of the cell on the left
** @return : the smallest value
*/
int most_smal(int up, int diagonal, int left)
{
    int smal_nbr = up;
    
    if (smal_nbr > diagonal)
    {
        smal_nbr = diagonal;
    }
    
    if (smal_nbr > left)
    {
        smal_nbr = left;
    }

    return smal_nbr;
}

/*
** Short description : Fill an int array where each cell holds the size of the biggest square
** whose bottom-right corner is that cell, then draw the biggest square in seed.
**
** @param : seed the map (without the first line of the file)
** @param : stat_file the struct holding raw, lentgh and size
** @return : seed, with the biggest square drawn with 'x'
*/
char* where_square(char* seed, t_file_bsq* stat_file)
{   
    int* map = malloc(sizeof(*map) * stat_file->size);
    int index = 0;
    int raw = 0;
    int col = 0;
    int size_seed = my_strlen(seed);
    
    while (index != size_seed)
    {
        if (col >= stat_file->lentgh)
        {
            col = 0;
            raw += 1;
        }
        
        if (seed[index] != 'o' && seed[index] != '\n')
        {
            if (raw != 0 && col != 0)
            {
                if (map[((raw - 1) * (stat_file->lentgh) + col)] != 0 && map[((raw - 1) * (stat_file->lentgh) + (col - 1))] != 0 && map[(raw * (stat_file->lentgh) + (col - 1))] != 0)
                {
                    map[(raw * (stat_file->lentgh) + col)] = most_smal(map[((raw - 1) * (stat_file->lentgh) + col)], map[((raw - 1) * (stat_file->lentgh) + (col - 1))], map[(raw * (stat_file->lentgh) + (col - 1))]) + 1;
                }else{
                    map[(raw * (stat_file->lentgh) + col)] = 1;
                }
            }
            else
            {
                map[(raw * (stat_file->lentgh) + col)] = 1;
            }
            
            
        }else
        {
            map[(raw * (stat_file->lentgh) + col)] = 0;
        }
        
        col += 1;
        index += 1;
    }

    print_square(map, seed, stat_file);
    free(map);
    return seed;
}

/*
** Short description : Main logic of the program: get the map size, copy the map
** into a string, check that it is valid, then draw the biggest square and print the map.
**
** @param : file the path of the map file
** @return : 1 on success, -1 on error
*/
int my_bsq(char* file)
{
    t_file_bsq* stat_file = malloc(sizeof(*stat_file) * 1);
    if (stat_file == NULL) return -1;
    stat_file->file_name = file;
    
    if (init_struct_size(stat_file) == 0)
    {
        write(2, "[ERROR]: bad initialise stat_file\n", my_strlen("[ERROR]: bad initialise stat_file\n"));
        free(stat_file);
        return -1;
    }

    int fd = open_file(stat_file->file_name, O_RDONLY );

    if (fd == -1)
    {
        free(stat_file);
        return -1;
    }
    
    char* seed = my_malloc(sizeof(*seed) * (stat_file->size + 1));
    past_intro_seed(fd);
    
    if (read(fd, seed, stat_file->size) != stat_file->size)
    {
        free(stat_file);
        free(seed);
        close(fd);
        return -1;
    }

    if (seed_valid(seed, stat_file) == -1)
    {
        free(stat_file);
        free(seed);
        close(fd);
        return -1;
    }

    where_square(seed, stat_file);

    print_map(seed);

    close(fd);
    free(seed);
    free(stat_file);

    return 1;
}