
#include "../my_std.h" // stack print
#include "my_sort.h"

void mechakucha(List **list_a, List **list_b)
{
    List *small = NULL;
    List *cur = NULL;
    int i = 0;
    int j = 0;
    int small_index = 0;
    int len = 0;
    
    print_with_push(list_b, list_a, "pb");
    
    while(*list_a != NULL)
    {
        stack_print(*list_a, *list_b);
        small = NULL;
        cur = *list_a;
        i = 0;
        len = count_node(*list_a);
        while(i < len && cur != NULL)
        {
            if(small == NULL || small->num > cur->num)
            {
                small = cur;
                small_index = i;
            }
            cur = cur->next;
            ++i;
        }

        int num_a = 0;
        i = 0;
        cur = *list_a;
        while(i < len)
        {
            if(cur->num > (*list_b)->num)
                break;
            cur = cur->next;
            ++i;
        }
        num_a = cur->num;

        int num_b = 0;
        j = 0;
        cur = *list_b;
        len = count_node(*list_b);
        while(j < len )
        {
            if(cur->num < (*list_a)->num)
                break;
            cur = cur->next;
            ++j;
        }
        num_b = cur->num;

        if(i == 0 && num_a > (*list_b)->num)
        {

        }
        else if(j == 0 && num_b < (*list_a)->num)
        {
            
        }
        else if(i < j && i < small_index)
        {
            while(i > 0)
            {
                print_with_rotate(list_a, "ra");
                --i;
            }
        }
        else if(j < i && j < small_index )
        {
            while(j > 0)
            {
                print_with_rotate(list_b, "ra");
                --j;
            }
        }
        else if(small_index < i && small_index < j)
        {
            while(small_index < len/2 && small != *list_a)
            {
                print_with_rotate(list_a, "ra");
            }
            while(small_index > len/2 && small != *list_a)
            {
                print_with_reverse_rotate(list_a, "rra");
            }
        }
        
        print_with_push(list_b, list_a, "pb");
        stack_print(*list_a, *list_b);
    }

    while(*list_b != NULL)
        print_with_push(list_a, list_b, "pa");

}