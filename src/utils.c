#include <include.h>

/*
** Short description : Fill the first size characters of str with car.
**
** @param : str the buffer to fill
** @param : car the character to write
** @param : size the number of characters to write
** @return : str
*/
char* my_memeset(char* str, char car, int size)
{
    for (int i = 0; i < size; i++)
    {
        str[i] = car;
    }
    
    return str;
}

/* 
** Short description : The function atoi (Array TO Integer) convert string number into number.
** 
** @param : str it's string number
** @return : integer
*/
int my_atoi(char* str)
{
    int num = 0;
    char zero_char = '0'; 

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= '0' && str[i] <= '9')
        {
            while (zero_char < str[i])
            {
                num += 1;
                zero_char += 1;
            }
        }
        
        if (str[i + 1] == '\0' || str[i + 1] == 10)
        {
            return num;
        }
        
        zero_char = '0';
        num *= 10;
    }
    
    return num;
}

/*
** Short description : Count the characters of str before the '\0'.
**
** @param : str a string ending with '\0'
** @return : the length of str
*/
int my_strlen(char* str)
{
    int index = 0;

    while (str[index] != '\0')
    {
        index += 1;
    }

    return index;
}

/*
** Short description : Print str on the standard output.
**
** @param : str a string ending with '\0'
** @return : the number of characters written, -1 on error
*/
int my_putstr(char* str)
{
    return write(1, str, my_strlen(str));
}

/*
** Short description : Allocate size bytes filled with 0, print an error if malloc fails.
**
** @param : size the number of bytes to allocate
** @return : the allocated buffer, NULL on error
*/
void* my_malloc(int size)
{
    char* buff = malloc(sizeof(*buff) * (size));

    if (buff == NULL)
    {
        write(2, "[ERROR]: My malloc buffer null\n", my_strlen("[ERROR]: My malloc buffer null\n"));
        return NULL;
    }

    my_memeset(buff, 0, size);
    
    return buff;
}

/*
** Short description : Open file with open(2), print an error if it fails.
**
** @param : file the path of the file
** @param : flag the open flags (O_RDONLY...)
** @return : the file descriptor, -1 on error
*/
int open_file(char* file, int flag)
{
    int fd = open(file, flag);

    if (fd == -1)
    {
        write(2, "[ERROR]: file not found\n", my_strlen("[ERROR]: file not found\n"));
        return -1;
    }

    return fd;
}