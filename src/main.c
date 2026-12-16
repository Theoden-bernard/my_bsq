#include <include.h>

/*
** Short description : Entry point, check that a file is given then call my_bsq.
**
** @param : ac the number of arguments
** @param : av the arguments, av[1] is the map file
** @return : 0 on success, 1 if no file is given, -1 if my_bsq fails
*/
int main(int ac, char** av)
{
    if (ac < 2)
    {
        write(2, "[ERROR]: Not file\n", my_strlen("[ERROR]: Not file\n"));
        return 1;
    }
    
    (void)av[1];
    
    if (my_bsq(av[1]) != -1){
        return 0;
    }else{
        return -1;
    }

}