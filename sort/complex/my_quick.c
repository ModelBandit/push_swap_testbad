
#include "../../my_std.h" // stack print
#include "../my_sort.h"
#include <stdio.h>


// merge와의 차이. 선분할 후정렬과 선정렬 후분할
void my_quick(List **list_a, List **list_b, int max)
{
    my_quick_n_pivot(list_a, list_b, max, MAIN_PIVOT);

    // stack_print(*list_a, *list_b);

    while((*list_a)->num > (*list_a)->prev->num)
        print_with_reverse_rotate(list_a, "rra");
        // print_with_rotate(list_a, "ra");
    
    // stack_print(*list_a, *list_b);
}
void my_quick_n_pivot(List **list_a, List **list_b, int max, int max_pivot)
{
    printf("max / pivots: %d / %d\n", max, max_pivot);
    if(max == 2)
    {
        if((*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        print_with_rotate(list_a, "ra");
        print_with_rotate(list_a, "ra");
        return;
    }
    else if(max == 1)
    {
        print_with_rotate(list_a, "ra");
        return;
    }
    else if(max == 0)
    {
        return;
    }

    if(max < max_pivot)
        max_pivot = max; 
    List **pivot_arr = (List**)malloc(sizeof(List*) * max_pivot);
    int *sections_len = (int*)malloc(sizeof(int) * max_pivot);
    int i = 0;
    int j = 0;
    List *cur = *list_a; 
    while(i < max_pivot)
    {
        pivot_arr[i] = cur;
        sections_len[i] = 0;
        cur = cur->next;
        // printf("%d: %d\n", i, pivot_arr[i]->num);
        ++i;
    }
    // 굳이 다른데로 뺑뺑이 돌리면 복잡하니 그냥 min값을 pivot으로 잡음
    // stack_print(*list_a, *list_b);

    i = 0;
    j = 0;
    // stack_print(*list_a, *list_b);
    if(isbull(*list_a, max_pivot))
    {
        my_quick_part_old(list_a, list_b, 0, max_pivot-1);
        
        while(j < max_pivot - 1)
        {
            print_with_reverse_rotate(list_a, "rra");
            ++j;
        }
    }
    // stack_print(*list_a, *list_b);
    i = 0;
    cur = *list_a; 
    while(i < max_pivot)
    {
        pivot_arr[i] = *list_a;
        sections_len[i] = 0;
        // printf("%d: %d\n", i, pivot_arr[i]->num);
        print_with_rotate(list_a, "ra");
        ++i;
    }

    // stack_print(*list_a, *list_b);

    i = 0;
    int count = 0;
    while(i < max - max_pivot)
    {
        j = 0;
        // stack_print(*list_a, *list_b);
        while(j < max_pivot)
        {
            // 한번 돌때마다 세번씩
            // stack_print(*list_a, *list_b);
            if(count_compare() && pivot_arr[j]->num > (*list_a)->num)
            {
                // printf("hit: %d > %d\n",pivot->num , (*list_a)->num);
                print_with_push(list_b, list_a, "pb");
                ++sections_len[j];
                ++count;
                break;
            }
            ++j;
        }
        if(j == max_pivot)
        {
            // printf("miss: %d > %d\n",pivot->num , (*list_a)->num);
            print_with_rotate(list_a, "ra");
        }
        ++i;
        // stack_print(*list_a, *list_b);
    }

    // stack_print(*list_a, *list_b);
    while((*list_a)->num != pivot_arr[0]->num)
    {
        if(count > max/2)
            print_with_rotate(list_a, "ra");
        else 
            print_with_reverse_rotate(list_a, "rra");
    }
    // stack_print(*list_a, *list_b);

    i = 0;
    while(i < max_pivot)
    {
        // stack_print(*list_a, *list_b);
        j = 0;
        while(j < sections_len[i])
        {
            if(pivot_arr[i]->num > (*list_b)->num)
            {
                print_with_push(list_a, list_b, "pa");
                ++j;
            }
            else
                print_with_rotate(list_b, "rb");
        }
        // stack_print(*list_a, *list_b);

        // N중 피봇
        // if(sections_len[i] >= SUB_PIVOT)
            // my_quick_n_pivot(list_a, list_b, sections_len[i], max_pivot);
        // 노말
        // else
            my_quick_part_old(list_a, list_b, 0, sections_len[i]);
        if(pivot_arr[i]->num == (*list_a)->num)
            print_with_rotate(list_a, "ra");

        printf("cur(%d, %d)\n", max, max_pivot);
        // stack_print(*list_a, *list_b);
        ++i;
    }
    // if(pivot_arr[i]->num == (*list_a)->num)
    //     print_with_rotate(list_a, "ra");
    
    i = 0;
    j = 0;
    while(i < max_pivot)
    {
        j += sections_len[i];
        ++i;
    }

    // stack_print(*list_a, *list_b);
    if(0 < max - (j + max_pivot))
    {
        printf("cur(%d, %d)\n", max, max_pivot);
        printf("my_quick_part(%d, %d)\n", max - (j + max_pivot), max_pivot);
        fflush(stdout);
        my_quick_n_pivot(list_a, list_b, max - (j + max_pivot), max_pivot);
    }

    free(pivot_arr);
    free(sections_len);

    stack_print(*list_a, *list_b);
}

void my_quick_dual(List **list_a, List **list_b, int min, int max)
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
    int i = 0;
    int sec1_len = 0;
    int sec2_len = 0;
    // 굳이 다른데로 뺑뺑이 돌리면 복잡하니 그냥 min값을 pivot으로 잡음
    // stack_print(*list_a, *list_b);

    if(pivot1->num > pivot2->num)
        print_with_swap(*list_a, "sa");
    print_with_rotate(list_a, "ra");
    print_with_rotate(list_a, "ra");

    stack_print(*list_a, *list_b);
    i = min;
    while(i <= max-2)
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

    if(min + sec1_len + sec2_len < max)
        my_quick_part(list_a, list_b, min + sec1_len + sec2_len + 2, max);
}

void my_quick_base(List **list_a, List **list_b, int min, int max)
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
        if(b_len > max/2)
            print_with_rotate(list_a, "ra");
        else 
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