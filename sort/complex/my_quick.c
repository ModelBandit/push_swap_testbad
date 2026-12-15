
#include "../../my_std.h" // stack print
#include "../my_sort.h"
#include <stdio.h>

// merge와의 차이. 선분할 후정렬과 선정렬 후분할
void my_quick(List **list_a, List **list_b, int min, int max)
{
    my_quick_part(list_a, list_b, min, max);

    // stack_print(*list_a, *list_b);

    while((*list_a)->num > (*list_a)->prev->num)
        print_with_rotate(list_a, "ra");
    
    // stack_print(*list_a, *list_b);
}
void my_quick_part(List **list_a, List **list_b, int min, int max)
{
    printf("min/max: %d / %d\n", min, max);
    if(max - min == 1 && (*list_a)->num > (*list_a)->next->num)
    {
        print_with_swap(*list_a, "sa");
        print_with_rotate(list_a, "ra");
        return;
    }
    else if(min > max)
    {
        return;
    }


    // 피봇. 흔히 중간값으로 잡으려고하지만 사실 큰 의미 없음. 그냥 빨리잡히거나 다루기 편한거 짚으면 됨
    List *pivot = *list_a; 
    int i = 0;
    int b_len;
    // 굳이 다른데로 뺑뺑이 돌리면 복잡하니 그냥 min값을 pivot으로 잡음
    // stack_print(*list_a, *list_b);

    // 문제 1
    // while(i < min)
    // {
    //     pivot = pivot->next;
    //     print_with_rotate(list_a, "ra");
    //     ++i;
    // }
    stack_print(*list_a, *list_b);
    i = min;
    while(i <= max)
    {
        // stack_print(*list_a, *list_b);
        if(count_compare() && pivot->num > (*list_a)->num)
        {
            printf("hit: %d > %d\n",pivot->num , (*list_a)->num);
            print_with_push(list_b, list_a, "pb");
        }
        else
        {
            printf("miss: %d > %d\n",pivot->num , (*list_a)->num);
            print_with_rotate(list_a, "ra");
        }
        ++i;
        // stack_print(*list_a, *list_b);
    }
    while((*list_a)->num != pivot->num)
    {
        print_with_reverse_rotate(list_a, "rra");
    }
    b_len = count_node(*list_b);
    stack_print(*list_a, *list_b);
    while(*list_b != NULL)
    {
        print_with_push(list_a, list_b, "pa");
    }
    stack_print(*list_a, *list_b);

    // 문제 2
    // i = 0;
    // while(i < min)
    // {
    //     print_with_reverse_rotate(list_a, "rra");
    //     ++i;
    // }

    stack_print(*list_a, *list_b);
    my_quick_part(list_a, list_b, min, min + b_len - 1);
    print_with_rotate(list_a, "ra");
    stack_print(*list_a, *list_b);

    if(min + b_len + 1 < max)
        my_quick_part(list_a, list_b, min + b_len + 1, max);
}

/*퀵 정렬

병합정렬에 비해서 정렬 도중에 정렬확정이 나는 노드가 발생함.
그에따라 rot가 덜 발생함에 따라서 병목이 많이 줄어듬.
다만 여전히 과제에서 제시하는 명세에 맞추기에는 약간 모자름

v2
우연하게 정렬이 되어서 2100정도로 많이 낮췄다고 생각했는데 다시보니 헷갈려서 고쳐보니 base로 돌아옴.
*/