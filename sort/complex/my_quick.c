
#include "../../my_std.h" // stack print
#include "../my_sort.h"
#include <stdio.h>


// merge와의 차이. 선분할 후정렬과 선정렬 후분할
void my_quick(List **list_a, List **list_b, int max)
{
    my_quick_base(list_a, list_b, max);
    // my_quick_dual(list_a, list_b, max);

    // stack_print(*list_a, *list_b);

    while((*list_a)->num > (*list_a)->prev->num)
        print_with_reverse_rotate(list_a, "rra");
        // print_with_rotate(list_a, "ra");
    
    // stack_print(*list_a, *list_b);
}
/*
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
        my_quick_base(list_a, list_b, max_pivot-1);
        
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
                // printf("hit: %d > %d\n",pivot , (*list_a)->num);
                print_with_push(list_b, list_a, "pb");
                ++sections_len[j];
                ++count;
                break;
            }
            ++j;
        }
        if(j == max_pivot)
        {
            // printf("miss: %d > %d\n",pivot , (*list_a)->num);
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
            my_quick_base(list_a, list_b, sections_len[i]);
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

*/

void my_quick_dual(List **list_a, List **list_b, int max)
{
    if(max <= 2)
    {
        if((*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        return;
    }
    printf("max: %d\n", max);

    // 피봇. 흔히 중간값으로 잡으려고하지만 사실 큰 의미 없음. 그냥 빨리잡히거나 다루기 편한거 짚으면 됨
    reset_node_index_len(*list_a, max);
    List *pivot = NULL;
    find_center_node(*list_a, max, 2, &pivot); 
    int i = 0;
    int revert = 0;
    int sec1_len = 0;
    int sec2_len = 0;
    int miss = 0;
    
    if(pivot->index == pivot->next->index)
    {
        my_quick_base_fix(list_a, list_b, max);
        return;
    }
    stack_print(*list_a, *list_b);
    i = seek_center_node(*list_a, pivot->index, max);
    revert -= i;
    while(i != 0)
    {
        // stack_print(*list_a, *list_b);
        if(i < 0)
        {
            print_with_reverse_rotate(list_a, "rra");
            ++i;
        }
        else
        {
            print_with_rotate(list_a, "ra");
            --i;
        }
    }
    print_with_push(list_b, list_a, "pb");

    while(revert != 0)
    {
        // stack_print(*list_a, *list_b);
        if(revert < 0)
        {
            print_with_reverse_rotate(list_a, "rra");
            ++revert;
        }
        else
        {
            print_with_rotate(list_a, "ra");
            --revert;
        }
    }

    stack_print(*list_a, *list_b);
    i = seek_center_node(*list_a, pivot->next->index, max-1);
    revert -= i;
    while(i != 0)
    {
        // stack_print(*list_a, *list_b);
        if(i < 0)
        {
            print_with_reverse_rotate(list_a, "rra");
            ++i;
        }
        else
        {
            print_with_rotate(list_a, "ra");
            --i;
        }
    }
    print_with_push(list_b, list_a, "pb");
    stack_print(*list_a, *list_b);


    stack_print(*list_a, *list_b);
    while(revert != 0)
    {
        // stack_print(*list_a, *list_b);
        if(revert < 0)
        {
            print_with_reverse_rotate(list_a, "rra");
            ++revert;
        }
        else
        {
            print_with_rotate(list_a, "ra");
            --revert;
        }
    }

    print_with_push(list_a, list_b, "pa");
    print_with_push(list_a, list_b, "pa");
    print_with_rotate(list_a, "ra");
    print_with_rotate(list_a, "ra");

    stack_print(*list_a, *list_b);

    
    i = 0;
    while(i < max-2)
    {
        // stack_print(*list_a, *list_b);
        if(count_compare() && pivot->num > (*list_a)->num)
        {
            print_with_push(list_b, list_a, "pb");
            ++sec2_len;
        }
        else if(count_compare() && pivot->next->num > (*list_a)->num
        && pivot->num < (*list_a)->num)
        {
            print_with_push(list_b, list_a, "pb");
            ++sec1_len;
        }
        else
        {
            // printf("miss: %d > %d\n",pivot , (*list_a)->num);
            print_with_rotate(list_a, "ra");
            ++miss;
        }
        ++i;
        // stack_print(*list_a, *list_b);
    }
    stack_print(*list_a, *list_b);

    while(miss > 0)
    {
        print_with_reverse_rotate(list_a, "rra");
        --miss;
    }

    stack_print(*list_a, *list_b);

    print_with_reverse_rotate(list_a, "rra");
    i = 0;
    while(i < sec1_len)
    {
        if(pivot->next->num > (*list_b)->num && pivot->num < (*list_b)->num)
        {
            print_with_push(list_a, list_b, "pa");
            ++i;
        }
        else
        {
            print_with_rotate(list_b, "rb");
        }
    }

    stack_print(*list_a, *list_b);

    // 정렬만하고 넘기면 안됨
    my_quick_dual_fix(list_a, list_b, sec1_len);
    stack_print(*list_a, *list_b);

    print_with_reverse_rotate(list_a, "rra");
    i = 0;
    while(i < sec2_len)
    {
        if(pivot->num > (*list_b)->num)
        {
            print_with_push(list_a, list_b, "pa");
            ++i;
        }
        else
        {
            print_with_rotate(list_b, "rb");
        }
        stack_print(*list_a, *list_b);
    }

    stack_print(*list_a, *list_b);

    // 정렬하고 앞에꺼까지 넘겨야 함.
    my_quick_dual(list_a, list_b, sec2_len);
    stack_print(*list_a, *list_b);

    sort_result(list_a, sec1_len);
    sort_result(list_a, sec2_len-1);

    stack_print(*list_a, *list_b);

    my_quick_dual(list_a, list_b, max - (sec1_len + sec2_len + 2));
    stack_print(*list_a, *list_b);
    clear_list(&pivot);
}

void sort_result(List **list_a, int max)
{
    stack_print(*list_a, *list_a);
    // if((*list_a)->prev->num < (*list_a)->num)
    //     print_with_swap(*list_a, "sa");
    if(max == 3)
    {
        if((*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        print_with_rotate(list_a, "ra");
        if((*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        print_with_reverse_rotate(list_a, "rra");
        if((*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        print_with_rotate(list_a, "ra");
        print_with_rotate(list_a, "ra");
        print_with_rotate(list_a, "ra");
        stack_print(*list_a, *list_a);
        return;
    }
    else if(max == 2)
    {
        if((*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        print_with_rotate(list_a, "ra");
        print_with_rotate(list_a, "ra");
        stack_print(*list_a, *list_a);
        return;
    }
    else if(max == 1)
    {
        print_with_rotate(list_a, "ra");
        stack_print(*list_a, *list_a);
        return;
    }
    while(max > 0)
    {
        print_with_rotate(list_a, "ra");
        --max;
    }
    stack_print(*list_a, *list_a);
}
// 정렬 후 조정없는 버전
void my_quick_dual_fix(List **list_a, List **list_b, int max)
{
    if(max <= 2)
    {
        if((*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        return;
    }
    printf("max: %d\n", max);

    // 피봇. 흔히 중간값으로 잡으려고하지만 사실 큰 의미 없음. 그냥 빨리잡히거나 다루기 편한거 짚으면 됨
    reset_node_index_len(*list_a, max);
    List *pivot = NULL;
    find_center_node(*list_a, max, 2, &pivot); 
    int i = 0;
    int revert = 0;
    int sec1_len = 0;
    int sec2_len = 0;
    int miss = 0;
    
    stack_print(*list_a, *list_b);
    i = seek_center_node(*list_a, pivot->index, max);
    revert -= i;
    while(i != 0)
    {
        // stack_print(*list_a, *list_b);
        if(i < 0)
        {
            print_with_reverse_rotate(list_a, "rra");
            ++i;
        }
        else
        {
            print_with_rotate(list_a, "ra");
            --i;
        }
    }
    print_with_push(list_b, list_a, "pb");
    stack_print(*list_a, *list_b);
    i = seek_center_node(*list_a, pivot->next->index, max-1);
    revert -= i;
    while(i != 0)
    {
        // stack_print(*list_a, *list_b);
        if(i < 0)
        {
            print_with_reverse_rotate(list_a, "rra");
            ++i;
        }
        else
        {
            print_with_rotate(list_a, "ra");
            --i;
        }
    }
    print_with_push(list_b, list_a, "pb");
    stack_print(*list_a, *list_b);


    stack_print(*list_a, *list_b);
    while(revert != 0)
    {
        // stack_print(*list_a, *list_b);
        if(revert < 0)
        {
            print_with_reverse_rotate(list_a, "rra");
            ++revert;
        }
        else
        {
            print_with_rotate(list_a, "ra");
            --revert;
        }
    }

    print_with_push(list_a, list_b, "pa");
    print_with_push(list_a, list_b, "pa");
    print_with_rotate(list_a, "ra");
    print_with_rotate(list_a, "ra");

    stack_print(*list_a, *list_b);

    
    i = 0;
    while(i < max-2)
    {
        // stack_print(*list_a, *list_b);
        if(count_compare() && pivot->num > (*list_a)->num)
        {
            print_with_push(list_b, list_a, "pb");
            ++sec2_len;
        }
        else if(count_compare() && pivot->next->num > (*list_a)->num
        && pivot->num != (*list_a)->num)
        {
            print_with_push(list_b, list_a, "pb");
            ++sec1_len;
        }
        else
        {
            // printf("miss: %d > %d\n",pivot , (*list_a)->num);
            print_with_rotate(list_a, "ra");
            ++miss;
        }
        ++i;
        // stack_print(*list_a, *list_b);
    }

    while(miss > 0)
    {
        print_with_reverse_rotate(list_a, "rra");
        --miss;
    }

    stack_print(*list_a, *list_b);

    print_with_reverse_rotate(list_a, "rra");
    i = 0;
    while(i < sec1_len)
    {
        if(pivot->next->num > (*list_b)->num && pivot->num < (*list_b)->num)
        {
            print_with_push(list_a, list_b, "pa");
            ++i;
        }
        else
        {
            print_with_rotate(list_b, "rb");
        }
    }

    stack_print(*list_a, *list_b);

    // 정렬만하고 넘기면 안됨
    my_quick_dual_fix(list_a, list_b, sec1_len);
    stack_print(*list_a, *list_b);

    print_with_reverse_rotate(list_a, "rra");
    i = 0;
    while(i < sec2_len)
    {
        if(pivot->num > (*list_b)->num)
        {
            print_with_push(list_a, list_b, "pa");
            ++i;
        }
        else
        {
            print_with_rotate(list_b, "rb");
        }
        stack_print(*list_a, *list_b);
    }

    stack_print(*list_a, *list_b);

    // 정렬하고 앞에꺼까지 넘겨야 함.
    my_quick_dual_fix(list_a, list_b, sec2_len);

    stack_print(*list_a, *list_b);

    my_quick_dual(list_a, list_b, max - (sec1_len + sec2_len + 2));
    stack_print(*list_a, *list_b);
    clear_list(&pivot);
}

void my_quick_base(List **list_a, List **list_b, int max)
{
    printf("max: %d\n", max);
    if(max == 3)
    {
        if((*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        print_with_rotate(list_a, "ra");
        if((*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        print_with_reverse_rotate(list_a, "rra");
        if((*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        print_with_rotate(list_a, "ra");
        print_with_rotate(list_a, "ra");
        print_with_rotate(list_a, "ra");
        return;
    }
    else if(max <= 1)
    {
        print_with_rotate(list_a, "ra");
        return;
    }

    // 피봇. 흔히 중간값으로 잡으려고하지만 사실 큰 의미 없음. 그냥 빨리잡히거나 다루기 편한거 짚으면 됨
    reset_node_index_len(*list_a, max);
    List *pivot = NULL;
    find_center_node(*list_a, max, 1, &pivot); 
    int i = 0;
    int b_len = 0;
    int miss = 0;
    
    i = 0;
    while(i < max)
    {
        // stack_print(*list_a, *list_b);
        if(count_compare() && pivot->num > (*list_a)->num)
        {
            print_with_push(list_b, list_a, "pb");
            ++b_len;
        }
        else
        {
            // printf("miss: %d > %d\n",pivot , (*list_a)->num);
            print_with_rotate(list_a, "ra");
            ++miss;
        }
        ++i;
        // stack_print(*list_a, *list_b);
    }
    while(miss > 0)
    {
        print_with_reverse_rotate(list_a, "rra");
        --miss;
    }
    stack_print(*list_a, *list_b);

    i = 0;
    while(i < b_len)
    {
        print_with_push(list_a, list_b, "pa");
        ++i;
    }

    stack_print(*list_a, *list_b);

    my_quick_base(list_a, list_b, b_len);

    stack_print(*list_a, *list_b);

    my_quick_base(list_a, list_b, max - b_len);

    stack_print(*list_a, *list_b);
    clear_list(&pivot);
}

void my_quick_base_fix(List **list_a, List **list_b, int max)
{
    printf("max: %d\n", max);
    if(max <= 2)
        return;
    // 피봇. 흔히 중간값으로 잡으려고하지만 사실 큰 의미 없음. 그냥 빨리잡히거나 다루기 편한거 짚으면 됨
    reset_node_index_len(*list_a, max);
    List *pivot = NULL;
    find_center_node(*list_a, max, 1, &pivot); 
    int i = 0;
    int b_len = 0;
    int miss = 0;
    
    i = 0;
    while(i < max)
    {
        // stack_print(*list_a, *list_b);
        if(count_compare() && pivot->num > (*list_a)->num)
        {
            print_with_push(list_b, list_a, "pb");
            ++b_len;
        }
        else
        {
            // printf("miss: %d > %d\n",pivot , (*list_a)->num);
            print_with_rotate(list_a, "ra");
            ++miss;
        }
        ++i;
        // stack_print(*list_a, *list_b);
    }
    while(miss > 0)
    {
        print_with_reverse_rotate(list_a, "rra");
        --miss;
    }
    stack_print(*list_a, *list_b);

    i = 0;
    while(i < b_len)
    {
        print_with_push(list_a, list_b, "pa");
        ++i;
    }

    stack_print(*list_a, *list_b);

    my_quick_base_fix(list_a, list_b, b_len);

    stack_print(*list_a, *list_b);

    my_quick_base_fix(list_a, list_b, max - b_len);

    stack_print(*list_a, *list_b);
    clear_list(&pivot);
}

/*퀵 정렬

병합정렬에 비해서 정렬 도중에 정렬확정이 나는 노드가 발생함.
그에따라 rot가 덜 발생함에 따라서 병목이 많이 줄어듬.
다만 여전히 과제에서 제시하는 명세에 맞추기에는 약간 모자름

v2
우연하게 정렬이 되어서 2100정도로 많이 낮췄다고 생각했는데 다시보니 헷갈려서 고쳐보니 base로 돌아옴.
*/