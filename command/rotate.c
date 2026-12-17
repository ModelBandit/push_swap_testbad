#include "print_command.h"


// HEAD TO TAIL
void print_with_rotate(List **head, const char *str)
{
    ft_putendl_fd((char*)str, 1);
    rotation(head);
    ++command_count;
    if(str[1] == 'a')
        ++rot_A_count;
    if(str[1] == 'b')
        ++rot_B_count;
}

// HEAD TO TAIL
void print_with_rotaterotate(List **list_a, List **list_b)
{
    ft_putendl_fd("rr", 1);
    rotation(list_a);
    rotation(list_b);
    ++command_count;
    ++rot_A_count;
    ++rot_B_count;
}