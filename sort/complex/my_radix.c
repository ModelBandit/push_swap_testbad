
#include "../../my_std.h" // stack print
#include "../my_sort.h"
#include <stdio.h>

void my_radix(List **list_a, List **list_b)
{
    while(*list_a != NULL)
        print_with_push(list_b, list_a, "pb");

    int i;
    int len;
    int digit = 0b00000000000001;
    // stack_print(*list_a, *list_b);
    while(digit <= 0b10000000000000)
    {
        i = 0;
        len = count_node(*list_b);
        while(i < len && *list_b != NULL)
        {
            if(((*list_b)->num & digit) == digit)
                print_with_push(list_a, list_b, "pa");
            else
                print_with_rotate(list_b, "rb");
            ++i;
        }
        while(*list_a != NULL)
            print_with_push(list_b, list_a, "pb");
        // stack_print(*list_a, *list_b);
        digit = digit << 1;
    }

    while(*list_b != NULL)
        print_with_push(list_a, list_b, "pa");
    // stack_print(*list_a, *list_b);

    List *cur = *list_a;
    i = 0;
    len = count_node(*list_a) - 1;

    while(i < len)
    {
        if(cur->num > cur->next->num)
        {
            printf("err\n");
            exit(0);
        }
        cur = cur->next;
        ++i;
    }
}

// void radix_to_b(List **list_a, List **list_b, int digit)
// {
    
// }

// void radix_to_a(List **list_a, List **list_b, int digit)
// {

// }