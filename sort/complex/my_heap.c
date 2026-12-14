
#include "../../my_std.h" // stack print
#include "../my_sort.h"

/*
현재 depth가 늘어남에 따라서 left, right가 더 밀리는 현상이 구현되지 않아
depth1까지만 돌아가는 상태
ps 코드정리 필요함
*/
// A, B, 0, 1
void my_heap(List **list_a, List **list_b)
{
    if(*list_a == NULL)
        return;
    stack_print(*list_a, *list_b);

    print_with_push(list_b, list_a, "pb");
    int len = count_node(*list_b);
    // 첫 둘은 같은 플로우로 굴릴 수 있음
    if(len <= 2)
    {
        if((*list_b)->num < (*list_b)->next->num)
            print_with_rotate(list_b, "rb"); // 스왑이나 로테나 크게 중요하지 않음
    }
    // 여기부터는 최소 3개짜리. 중심노드 위치가 n번이라 칠때 리프로 2n+1, 2n+2와 비교하여 정렬함.
    else
    {
        print_with_rotate(list_b, "rb"); // 힙정렬에서 새로 추가된 노드는 leaf의 좌측부터 채워짐
        int depth = 0; // 깊이 측정
        int width = 1; // 넓이
        while(width < len)
        {
            ++depth;
            width = width + (width * 2); // 어디 쓰기보단 len으로 깊이 측정 하려고 필요한 것
        }

        stack_print(*list_a, *list_b);
        // depth가 1이면 0만 정렬되면 됨. 즉 depth가 n이면 n - 1에 해당하는 깊이만 정렬하면 됨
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

// B, A, 0, n-1
void rebuild_heap(List **dst, List **src, int cur_depth, int max_depth)
{
    stack_print(*src, *dst);
    // 2(n)depth라면 1까지라 0, 1 (< n) 만 동작하면 됨
    // 추가로 가장 높은 depth에서 낮은쪽부터 정렬을 시작함
    if(cur_depth < max_depth)
        rebuild_heap(dst, src, cur_depth + 1, max_depth);

    // 밖에서 하면 깔끔하겠지만 너무 헷갈리니 분리해서 다시 처리중
    int len = count_node(*dst);
    int i = 0;
    int prev_index = 0;
    int leaf_pos = 0; // 같은 depth를 가진 모든 노드를 순회해야해서 필요함.
    int width = 1;
    int rot_count = 0; // 예비. 회전횟수 기록 후 함수 종료시 이전상태로 되돌림
    while(len - (width * 2) > 0)
    {
        len -= width;
        prev_index += leaf_pos;
        leaf_pos = 0;
        i = 0;
        while(i < cur_depth)
        {
            print_with_rotate(dst, "rb");
            ++rot_count;
            ++leaf_pos;
            ++i;
        }
        width *= 2;
    }
    len -= width;

    // 해당 플로우 점검 필요함.
    List *left;
    List *right;
    while(len > 0)
    {
        left = (*dst)->next;
        right = (*dst)->next->next;
        // ---
        /* TODO
        노드가 4개일때 depth는 2지만 리프는 1번 노드가 가지게 됨.
        게다가 리프도 하나만 가지게 되기 때문에 이것에 대한 처리가 필요함
        -> 예비처리로 2씩 까서 정리
        
        */
        i = 0;
        while(len > 0)
        {
            left = left->next;
            if(len >= 2)
                right = right->next;
            else
                right = NULL;
            len -= 2;
        }
        // ---

        if(right != NULL && left->num > right->num)
        {
            List *temp = left;
            left = right;
            right = temp;
        }
        if((*dst)->num < left->num) // center의 리프 중 작은쪽과 비교
        {
            stack_print(*src, *dst);
            print_with_push(src, dst, "pa"); 
            // stack_print(*src, *dst);
            i = 0;
            while((*dst)->num != left->num)
            {
                print_with_rotate(dst, "rb");
                // stack_print(*src, *dst);
                ++i;
            }
            // stack_print(*src, *dst);
            print_with_push(src, dst, "pa");
            print_with_swap(*src, "sa");
            print_with_push(dst, src, "pb");
            // stack_print(*src, *dst);
            while(0 < i)
            {
                print_with_reverse_rotate(dst, "rrb");
                --i;
            }
            stack_print(*src, *dst);
            print_with_push(dst, src, "pb");
            stack_print(*src, *dst);
        }
        if(right != NULL && (*dst)->num > right->num) // center의 리프 중 큰쪽과 비교
        {
            stack_print(*src, *dst);
            print_with_push(src, dst, "pa"); 
            i = 0;
            while((*dst)->num != right->num)
            {
                print_with_rotate(dst, "rb");
                ++i;
            }
            stack_print(*src, *dst);
            print_with_push(src, dst, "pa"); 
            print_with_swap(*src, "sa");
            print_with_push(dst, src, "pb");
            while(0 < i)
            {
                print_with_reverse_rotate(dst, "rrb");
                --i;
            }
            stack_print(*src, *dst);
            print_with_push(dst, src, "pb");
            stack_print(*src, *dst);
        }

        len -= 2 * prev_index;
        ++prev_index;
    }
    while(rot_count > 0)
    {
        print_with_reverse_rotate(dst, "rrb");
        --rot_count;
    }
    stack_print(*src, *dst);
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