
#include "../../my_std.h" // stack print
#include "../my_sort.h"
#include <stdio.h>

#define SPLIT 3

// merge와의 차이. 선분할 후정렬과 선정렬 후분할
void my_quick(List **list_a, List **list_b, int min, int max)
{
    my_quick_part(list_a, list_b, min, max);
    // my_quick_part_old(list_a, list_b, min, max);

    // stack_print(*list_a, *list_b);

    while((*list_a)->num > (*list_a)->prev->num)
        print_with_reverse_rotate(list_a, "ra");
    
    // stack_print(*list_a, *list_b);
}
void my_quick_part(List **list_a, List **list_b, int min, int max)
{
    printf("min/max: %d / %d\n", min, max);
    if(max - min == 1)
    {
        if((*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        print_with_rotate(list_a, "ra");
        print_with_rotate(list_a, "ra");
        return;
    }
    else if(min >= max)
    {
        print_with_rotate(list_a, "ra");
        return;
    }

    // 피봇. 흔히 중간값으로 잡으려고하지만 사실 큰 의미 없음. 그냥 빨리잡히거나 다루기 편한거 짚으면 됨
    List *pivot1 = *list_a; 
    List *pivot2 = pivot1->next; 
    List *pivot3 = pivot2->next; 
    int i = 3;
    int sec1_len = 0;
    int sec2_len = 0;
    int sec3_len = 0;
    // 굳이 다른데로 뺑뺑이 돌리면 복잡하니 그냥 min값을 pivot으로 잡음
    // stack_print(*list_a, *list_b);

    if(pivot1->num > pivot2->num)
        print_with_swap(*list_a, "sa");
    print_with_rotate(list_a, "ra");
    if(pivot2->num > pivot3->num)
        print_with_swap(*list_a, "sa");
    print_with_rotate(list_a, "ra");
    print_with_rotate(list_a, "ra");

    stack_print(*list_a, *list_b);
    i = min;
    while(i <= max-3)
    {
        // stack_print(*list_a, *list_b);
        if(count_compare() && pivot1->num > (*list_a)->num)
        {
            // printf("hit: %d > %d\n",pivot->num , (*list_a)->num);
            print_with_push(list_b, list_a, "pb");
            ++sec1_len;
        }
        else if(count_compare() && pivot2->num > (*list_a)->num)
        {
            // printf("hit: %d > %d\n",pivot->num , (*list_a)->num);
            print_with_push(list_b, list_a, "pb");
            ++sec2_len;
        }
        else if(count_compare() && pivot3->num > (*list_a)->num)
        {
            // printf("hit: %d > %d\n",pivot->num , (*list_a)->num);
            print_with_push(list_b, list_a, "pb");
            ++sec3_len;
        }
        else
        {
            // printf("miss: %d > %d\n",pivot->num , (*list_a)->num);
            print_with_rotate(list_a, "ra");
        }
        ++i;
        // stack_print(*list_a, *list_b);
    }

    // stack_print(*list_a, *list_b);
    while((*list_a)->num != pivot1->num)
    {
        // if(sec1_len + sec2_len < (max-min)/2)
        //     print_with_rotate(list_a, "ra");
        // else
        print_with_reverse_rotate(list_a, "rra");
    }
    // stack_print(*list_a, *list_b);

    i = 0;
    while(i < sec1_len)
    {
        if(pivot1->num > (*list_b)->num)
        {
            print_with_push(list_a, list_b, "pa");
            ++i;
        }
        else
            print_with_rotate(list_b, "rb");
    }

    // stack_print(*list_a, *list_b);

    my_quick_part(list_a, list_b, min, min + sec1_len - 1);
    if(pivot1->num == (*list_a)->num)
        print_with_rotate(list_a, "ra");

    // stack_print(*list_a, *list_b);
    i = 0;
    while(i < sec2_len)
    {
        if(pivot2->num > (*list_b)->num)
        {
            print_with_push(list_a, list_b, "pa");
            ++i;
        }
        else
        {
            print_with_rotate(list_b, "rb");
        }
    }
    // stack_print(*list_a, *list_b);

    my_quick_part(list_a, list_b, min, min + sec2_len - 1);
    if(pivot2->num == (*list_a)->num)
        print_with_rotate(list_a, "ra");

    // stack_print(*list_a, *list_b);
    i = 0;
    while(i < sec3_len)
    {
        if(pivot3->num > (*list_b)->num)
        {
            print_with_push(list_a, list_b, "pa");
            ++i;
        }
        else
        {
            print_with_rotate(list_b, "rb");
        }
    }
    // stack_print(*list_a, *list_b);

    my_quick_part(list_a, list_b, min, min + sec3_len - 1);
    if(pivot3->num == (*list_a)->num)
        print_with_rotate(list_a, "ra");

    // stack_print(*list_a, *list_b);

    if(min + sec1_len + sec2_len + sec3_len < max)
        my_quick_part(list_a, list_b, min + sec1_len + sec2_len + sec3_len + 3, max);
}

void my_quick_part_old(List **list_a, List **list_b, int min, int max)
{
    printf("min/max: %d / %d\n", min, max);
    if(max - min == 1)
    {
        if((*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        print_with_rotate(list_a, "ra");
        return;
    }
    else if(min >= max)
    {
        return;
    }

    // 피봇. 흔히 중간값으로 잡으려고하지만 사실 큰 의미 없음. 그냥 빨리잡히거나 다루기 편한거 짚으면 됨
    List *pivot = *list_a; 
    int i = 0;
    int b_len = 0;
    // 굳이 다른데로 뺑뺑이 돌리면 복잡하니 그냥 min값을 pivot으로 잡음
    // stack_print(*list_a, *list_b);

    // stack_print(*list_a, *list_b);
    i = min;
    while(i <= max)
    {
        // stack_print(*list_a, *list_b);
        if(count_compare() && pivot->num > (*list_a)->num)
        {
            // printf("hit: %d > %d\n",pivot->num , (*list_a)->num);
            print_with_push(list_b, list_a, "pb");
            ++b_len;
        }
        else
        {
            // printf("miss: %d > %d\n",pivot->num , (*list_a)->num);
            print_with_rotate(list_a, "ra");
        }
        ++i;
        // stack_print(*list_a, *list_b);
    }

    // n중 분할 퀵을 위한 자리
    /* 조건.
        1. 당장은 한번만 호출시킬것.
    */
    // if(max - b_len - 1 > NUM_ARR / SPLIT)
    // {
    //     print_with_rotate(list_a, "ra");
    //     my_quick_part(list_a, list_b, min + b_len + 1, max);
    //     print_with_reverse_rotate(list_a, "rra");
    // }
    // n중 분할 퀵을 위한 자리

    /* 개선의 여지
    r과 rr중에 뭐가 더 빠른지 알아서 처리.*/
    while((*list_a)->num != pivot->num)
    {
        print_with_reverse_rotate(list_a, "rra");
    }
    // stack_print(*list_a, *list_b);

    i = 0;
    while(i < b_len)
    {
        print_with_push(list_a, list_b, "pa");
        ++i;
    }
    // stack_print(*list_a, *list_b);

    // stack_print(*list_a, *list_b);
    my_quick_part_old(list_a, list_b, min, min + b_len - 1);

    print_with_rotate(list_a, "ra");
    // stack_print(*list_a, *list_b);

    if(b_len == 0)
        b_len = 1;
    if(min + b_len < max)
        my_quick_part_old(list_a, list_b, min + b_len, max);
}

/*퀵 정렬

병합정렬에 비해서 정렬 도중에 정렬확정이 나는 노드가 발생함.
그에따라 rot가 덜 발생함에 따라서 병목이 많이 줄어듬.
다만 여전히 과제에서 제시하는 명세에 맞추기에는 약간 모자름

v2
우연하게 정렬이 되어서 2100정도로 많이 낮췄다고 생각했는데 다시보니 헷갈려서 고쳐보니 base로 돌아옴.
*/