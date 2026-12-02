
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
        stack_print(*list_a, *list_b);
        i = 0;
        len = count_node(*list_b);
        while(i < len && *list_b != NULL)
        {
            if(count_compare() && ((*list_b)->num & digit) == digit)
                print_with_push(list_a, list_b, "pa");
            else
                print_with_rotate(list_b, "rb");
            ++i;
        }
        i = 0;
        len = count_node(*list_a);
        stack_print(*list_a, *list_b);
        while(i < len)
        {
            if(count_compare() && ((*list_a)->num & (~digit)) <= (digit << 1))
            {
                printf("%d %d", ((*list_a)->num & (~digit)), (digit << 1));
                fflush(stdout);
                print_with_push(list_b, list_a, "pb");
            }
            else
                print_with_rotate(list_a, "ra");
            ++i;
        }
        stack_print(*list_a, *list_b);
        digit = digit << 1;
    }

    while(*list_b != NULL)
        print_with_push(list_a, list_b, "pa");
    // stack_print(*list_a, *list_b);

    // List *cur = *list_a;
    // i = 0;
    // len = count_node(*list_a) - 1;

    stack_print(*list_a, *list_b);
    // while(i < len)
    // {
    //     if(cur->num > cur->next->num)
    //     {
    //         printf("err\n");
    //         exit(0);
    //     }
    //     cur = cur->next;
    //     ++i;
    // }
}

void radix_MSD(List **list_a, List **list_b, int min, int max)
{
    radix_MSD_core(list_a, list_b, min, max, 0b10000000000000);

    // stack_print(*list_a, *list_b);

    // while((*list_a)->num > (*list_a)->prev->num)
    //     print_with_rotate(list_a, "ra");
    
}

void radix_MSD_core(List **list_a, List **list_b, int min, int max, int digit)
{
    if(digit == 0b0)
        return;
    // digit = 0b10000000000000;
    int i = 0;
    while(i <= max)
    {
        // stack_print(*list_a, *list_b);
        if(count_compare() && (digit & (*list_a)->num) == digit)
        {
            printf("hit: %d & %d\n",digit , (*list_a)->num);
            print_with_push(list_b, list_a, "pb");
        }
        else
        {
            printf("miss: %d & %d\n",digit , (*list_a)->num);
            print_with_rotate(list_a, "ra");
        }
        ++i;
        // stack_print(*list_a, *list_b);
    }

    i = 0;
    int b_len = count_node(*list_b) - 1;
    stack_print(*list_a, *list_b);
    while(i <= b_len)
    {
        if(count_compare() && ((*list_b)->num & (~digit)) >= (digit >> 1))
        {
            printf("%d %d", ((*list_b)->num & (~digit)), (digit >> 1));
            fflush(stdout);
            print_with_push(list_a, list_b, "pa");
        }
        else
            print_with_rotate(list_b, "rb");
        ++i;
    }
    stack_print(*list_a, *list_b);

    if(b_len > 1)
        --b_len;

    if(b_len > 0)
        radix_MSD_core(list_a, list_b, 0, b_len, digit >> 1);

    if(b_len + 1 < max - min)
        radix_MSD_core(list_a, list_b, b_len + 1, max - min, digit >> 1);
}

// void radix_to_b(List **list_a, List **list_b, int digit)
// {
    
// }

// void radix_to_a(List **list_a, List **list_b, int digit)
// {

// }