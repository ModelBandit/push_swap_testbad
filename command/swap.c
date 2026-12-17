#include "print_command.h"


void print_with_swap(List *head, const char *str)
{
    ft_putendl_fd((char*)str, 1);
    swap(head);
    ++command_count;
    if(str[1] == 'a')
        ++swap_A_count;
    if(str[1] == 'b')
        ++swap_B_count;
}

void print_with_swapswap(List *list_a, List *list_b)
{
    ft_putendl_fd("ss", 1);
    swap(list_a);
    swap(list_b);
    ++command_count;
    ++swap_A_count;
    ++swap_B_count;
}
