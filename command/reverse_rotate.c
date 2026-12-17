#include "print_command.h"


void print_with_reverse_rotate(List **head, const char *str)
{
    ft_putendl_fd((char*)str, 1);
    reverse_rotation(head);
    ++command_count;
    if(str[2] == 'a')
        ++rrot_A_count;
    if(str[2] == 'b')
        ++rrot_B_count;
}

// TAIL TO HEAD
void print_with_reverse_rotaterotate(List **list_a, List **list_b)
{
    ft_putendl_fd("rrr", 1);
    reverse_rotation(list_a);
    reverse_rotation(list_b);
    ++command_count;
    ++rrot_A_count;
    ++rrot_B_count;
}