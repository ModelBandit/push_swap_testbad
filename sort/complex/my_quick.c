
#include "../../my_std.h" // stack print
#include "../my_sort.h"
#include <stdio.h>

// merge와의 차이. 선분할 후정렬과 선정렬 후분할
void my_quick(List **list_a, List **list_b, int min, int max)
{
    my_quick_a(list_a, list_b, max);

    // stack_print(*list_a, *list_b);

    while((*list_a)->num > (*list_a)->prev->num)
        print_with_rotate(list_a, "ra");
    
    // stack_print(*list_a, *list_b);
}
void my_quick_a(List **list_a, List **list_b, int max)
{
    if(max < 2)
        return;

    List *pivot = *list_a;
    int i = 0;
    int pop_count = 0;
    
    // 피봇 이하 지정
    while(i < max)
    {
        if(pivot->num < (*list_a)->num)
        {
            print_with_push(list_b, list_a, "pb");
            ++pop_count;
        }
        else
            print_with_rotate(list_a, "ra");
        ++i;
    }

    // pop가 1번 초과. 즉 정렬할 거리가 있는 경우
    if(pop_count > 1)
    {
        print_with_rotate(list_a, "ra");
        my_quick_b(list_a, list_b, pop_count);
        print_with_reverse_rotate(list_a, "rra")
    }

    // pop갯수만큼 돌려놓음
    while(pop_count > 0)
    {
        print_with_push(list_a, list_b, "pa");
        --pop_count;
    }

    // 총 갯수가 2보다 큰경우 계속 정렬
    if(max - pop_count > 2)
    {
        print_with_rotate(list_b, "rb");
        my_quick_part(list_a, list_b, max - pop_count)
        print_with_reverse_rotate(list_b, "rrb")
    }
}

void my_quick_b(List **list_a, List **list_b, int max)
{
    List *pivot = *list_b;
    int i = 0;
    int pop_count = 0;
    
    // 피봇 이하 지정
    while(i < max)
    {
        if(pivot->num < (*list_b)->num)
        {
            print_with_push(list_a, list_b, "pa");
            ++pop_count;
        }
        else
            print_with_rotate(list_b, "rb");
        ++i;
    }

    // pop가 1번 초과. 즉 정렬할 거리가 있는 경우
    if(pop_count > 1)
    {
        print_with_rotate(list_b, "rb");
        my_quick_b(list_a, list_b, pop_count);
        print_with_reverse_rotate(list_b, "rrb")
    }
    
    // pop갯수만큼 돌려놓음
    while(pop_count > 0)
    {
        print_with_push(list_b, list_a, "pb");
        --pop_count;
    }

    // 총 갯수가 2보다 큰경우 계속 정렬
    if(max - pop_count > 2)
    {
        print_with_rotate(list_b, "rb");
        my_quick_part(list_a, list_b, max - pop_count)
        print_with_reverse_rotate(list_b, "rrb")
    }
}

/*퀵 정렬

병합정렬에 비해서 정렬 도중에 정렬확정이 나는 노드가 발생함.
그에따라 rot가 덜 발생함에 따라서 병목이 많이 줄어듬.
다만 여전히 과제에서 제시하는 명세에 맞추기에는 약간 모자름

v2
우연하게 정렬이 되어서 2100정도로 많이 낮췄다고 생각했는데 다시보니 헷갈려서 고쳐보니 base로 돌아옴.
*/