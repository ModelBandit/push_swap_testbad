#include "../command/print_command.h"

#ifndef COMMON_HEADER
#define COMMON_HEADER
#include "../data_structure/my_list.h"
#include "../libft/libft.h"
#endif

// simple sort

/* 버블 정렬
정렬안된 다른 노드의 값들을 비교하며 정렬하는 스타일
비교하며 정렬하는게 특징
*/
void bubble(List **list_a);
/* 선택 정렬
정렬안된 범위 내에서 대상을 특정하고 정렬하는 스타일
대상부터 선정하는게 특징
*/
void selection(List **list_a);
/* 삽입 정렬
일단 넘긴 풀(list b)에서 자리잡는 스타일
자리 만들고 꽂는게 특징
*/
void insert(List **list_a, List **list_b);

// complex
/* 병합정렬
선 분할 후 정렬
*/
void my_merge(List **list_a, List **list_b, int min, int max);\
/* 퀵정렬
선 정렬 후 분할
*/
void my_quick(List **list_a, List **list_b, int max);
// A에서 시작부터 len내에 있는 노드의 중간값을 가진 노드로 센터로 잡아줌
void sort_result(List **list_a, int max);
void find_center_node(List *list_a, int len, int list_count, List **list_arr);
int seek_center_node(List *list, int index, int len);
// 1단 피봇
void my_quick_base(List **list_a, List **list_b, int max);
// 2단 피봇
void my_quick_dual(List **list_a, List **list_b, int max);
// 구버전 호환 래퍼
void my_quick_dual_fix(List **list_a, List **list_b, int max);
void my_quick_base_fix(List **list_a, List **list_b, int max);

// 선택적 반환 추가된 버전(양수용)
void my_radix(List **list_a, List **list_b);
// 정지
void radix_MSD(List **list_a, List **list_b);
void radix_MSD_core(List **list_a, List **list_b, int min, int max, int digit);


// 정지
void my_heap(List **list_a, List **list_b);
void rebuild_heap(List **dst, List **src, int cur_depth, int max_depth);


// 뇌빼고 마음가는대로 가는 소팅
void mechakucha(List **list_a, List **list_b, int len);
void calc_rot_b_count(List *list_a, List *list_b, int **rot_b_arr, int len);