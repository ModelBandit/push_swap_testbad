
#include "../../my_std.h" // stack print
#include "../my_sort.h"


// A, B, 0, 1
void my_heap(List **list_a, List **list_b)
{
    if(*list_a == NULL)
        return;

    int len = count_node(*list_b);
    // if(len == 0)
    // {
    //     print_with_push(list_b, list_a, "pb");
    // }
    if(len <= 1)
    {
        print_with_push(list_b, list_a, "pb");
        if((*list_b)->num < (*list_b)->next->num)
            print_with_rotate(list_b, "rb"); // 스왑이나 로테나 크게 중요하지 않음
    }
    else
    {
        int depth = 0; // 깊이 측정
        int width = 1; // 넓이
        while(width < len)
        {
            ++depth;
            width *= 2;
        }

        print_with_push(list_b, list_a, "pb");
        rebuild_heap(list_b, list_a, 0, depth - 1);
    }

    my_heap(list_a, list_b);
}
/*
    int len = 0;
    int depth = 1;

    while(list_len <= len)
    {
        len += depth;
        depth *= 2;
    }
*/
// B, A, 2
void rebuild_heap(List **dst, List **src, int cur_depth, int max_depth)
{
    if(cur_depth < max_depth)
        rebuild_heap(dst, src, cur_depth + 1, max_depth);

    int i = 0;
    int gap = 0;
    while(i < cur_depth)
    {
        ++i;
    }
}
/*

        if((*dst)->num < (*dst)->next->num) // root left와 비교
        {
            print_with_push(src, dst, "pa"); 
            print_with_rotate(dst, "rb");
            print_with_push(dst, src, "pb"); 
            print_with_reverse_rotate(dst, "rrb");
        }
        if((*dst)->num < (*dst)->prev->num) // root right와 비교
        {
            print_with_reverse_rotate(dst, "rrb");
            print_with_push(src, dst, "pa"); 
            print_with_rotate(dst, "rb");
            print_with_push(dst, src, "pb"); 
        }
*/