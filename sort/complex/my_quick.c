#include "../../my_std.h"
#include "../my_sort.h"

/* B가 비어 있는 상태에서 시작한다. 전체 길이만큼 진행하면
 * 순환 리스트의 HEAD는 정렬의 첫 원소로 돌아온다. */
void my_quick(List **list_a, List **list_b, int max)
{
    // my_quick_base(list_a, list_b, max);
    my_quick_dual(list_a, list_b, max);
}

/* 0~3개는 정렬한 뒤 통과한다. 그보다 크면 기존처럼 이동만 한다. */
void sort_result(List **list_a, int max)
{
    if (max == 2 || max == 3)
    {
        if (count_compare() && (*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
    }
    if (max == 3)
    {
        print_with_rotate(list_a, "ra");
        if (count_compare() && (*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
        print_with_reverse_rotate(list_a, "rra");
        if (count_compare() && (*list_a)->num > (*list_a)->next->num)
            print_with_swap(*list_a, "sa");
    }
    for (int i = 0; i < max; ++i)
        print_with_rotate(list_a, "ra");
}

/* 공통 규칙: 앞 max개만 정렬하고, 다음 구간을 HEAD로 반환한다.
 * index 1은 최댓값이다. 피벗은 오른쪽 구간에 포함한다. */
void my_quick_base(List **list_a, List **list_b, int max)
{
    if (max <= 3)
    {
        sort_result(list_a, max);
        return;
    }
    reset_node_index_len(*list_a, max);
    List *cur = *list_a;
    int pivot = cur->num;
    for (int i = 0; i < max; ++i, cur = cur->next)
    {
        if (cur->index == max / 2)
        {
            pivot = cur->num;
            break;
        }
    }
    int low = 0;
    for (int i = 0; i < max; ++i)
    {
        if (count_compare() && (*list_a)->num < pivot)
        {
            print_with_push(list_b, list_a, "pb");
            ++low;
        }
        else
            print_with_rotate(list_a, "ra");
    }
    for (int i = 0; i < max - low; ++i)
        print_with_reverse_rotate(list_a, "rra");
    for (int i = 0; i < low; ++i)
        print_with_push(list_a, list_b, "pa");
    my_quick_base(list_a, list_b, low);
    my_quick_base(list_a, list_b, max - low);
}

/* 두 피벗을 이동시키지 않고 값으로만 경계를 정한다.
 * low < small, small <= mid < large, large <= high. */
void my_quick_dual(List **list_a, List **list_b, int max)
{
    if (max <= 3)
    {
        sort_result(list_a, max);
        return;
    }
    reset_node_index_len(*list_a, max);
    List *cur = *list_a;
    int small = cur->num;
    int large = cur->num;
    for (int i = 0; i < max; ++i, cur = cur->next)
    {
        if (cur->index == 2 * (max / 3))
            small = cur->num;
        if (cur->index == max / 3)
            large = cur->num;
    }
    int low = 0;
    int mid = 0;
    for (int i = 0; i < max; ++i)
    {
        if (count_compare() && (*list_a)->num < large)
        {
            if (count_compare() && (*list_a)->num < small)
                ++low;
            else
                ++mid;
            print_with_push(list_b, list_a, "pb");
        }
        else
            print_with_rotate(list_a, "ra");
    }
    int high = max - low - mid;
    for (int i = 0; i < high; ++i)
        print_with_reverse_rotate(list_a, "rra");
    /* pa는 앞에 쌓인다. 중간 구간부터 회수해야 low가 맨 앞에 온다. */
    for (int i = 0; i < mid; )
    {
        if (count_compare() && (*list_b)->num >= small)
        {
            print_with_push(list_a, list_b, "pa");
            ++i;
        }
        else
            print_with_rotate(list_b, "rb");
    }
    for (int i = 0; i < low; ++i)
        print_with_push(list_a, list_b, "pa");
    /* B가 비었을 때만 재귀한다. */
    my_quick_dual(list_a, list_b, low);
    my_quick_dual(list_a, list_b, mid);
    my_quick_dual(list_a, list_b, high);
}

/* 기존 이름 호환. 현재 구간 첫 원소에 HEAD를 남겨야 할 때만 사용. */
void my_quick_base_fix(List **list_a, List **list_b, int max)
{
    my_quick_base(list_a, list_b, max);
    for (int i = 0; i < max; ++i)
        print_with_reverse_rotate(list_a, "rra");
}

void my_quick_dual_fix(List **list_a, List **list_b, int max)
{
    my_quick_dual(list_a, list_b, max);
    for (int i = 0; i < max; ++i)
        print_with_reverse_rotate(list_a, "rra");
}
