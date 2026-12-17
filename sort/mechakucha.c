
#include "../my_std.h" // stack print
#include "my_sort.h"

// void mechakucha(List **list_a, List **list_b, int len)
// {
//     List *cur_a = *list_a;
//     List *cur_b = *list_b;
//     // int *push_a;
//     int *rot_a;
//     // int *push_b;
//     // int *rot_b;

//     int i = 0;
//     int j = 0;
//     int b_len = count_node(*list_b);
//     // push_a = (int*)malloc(sizeof(int) * (len - i - 1));
//     rot_a = (int*)malloc(sizeof(int) * len);
//     // push_b = (int*)malloc(sizeof(int) * (len - i - 1));
//     // rot_b = (int*)malloc(sizeof(int) * (len - i - 1));

//     print_with_push(list_b, list_a, "pb");
//     print_with_push(list_b, list_a, "pb");
//     if((*list_b)->num < (*list_b)->next->num)
//     {
//         print_with_swap(list_b, "sb");
//     }
//     b_len = count_node(*list_b);

//     while((*list_a) != NULL)
//     {
//         while(i < len - b_len)
//         {
//             j = 0;
//             rot_a[i] = 0;
//             b_len = count_node(*list_b);
//             while(j < b_len)
//             {
                
//             }
//         }
//     }
//     // free(push_a);
//     // free(rot_a);
//     // free(push_b);
//     // free(rot_b);

//     while(*list_b != NULL)
//         print_with_push(list_a, list_b, "pa");
// }

// void calc_rot_b_count(List *list_a, List *list_b, int *rot_b_arr, int len)
// {
//     List *cur_b;
//     int j;
//     int k;
//     int b_len;

//     j = 0;
//     j = 0;
//     b_len = count_node(list_b);
//     while(j < len)
//     {
//         rot_b_arr[j] = j;

//         k = 0;
//         cur_b = list_b;
//         while(k < b_len)
//         {
//             // 바로 추가 가능한지
//             if(list_a->num > cur_b->num)
//                 ++rot_b_arr[j];
            
//             cur_b = cur_b->next;
//             ++k;
//         }
//         ++j;
//     }
// }
