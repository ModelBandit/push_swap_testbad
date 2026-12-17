#include "sort/my_sort.h"
#include <time.h>

#ifndef COMMON_HEADER
#define COMMON_HEADER
#include "data_structure/my_list.h"
#include "libft/libft.h"
#endif

// 랜덤 배열 생성용
#define NUM_ARR 100
#define MAIN_PIVOT NUM_ARR/2
#define MY_RANDOM_RANGE 10000
#define RAND_VALUE (rand() % MY_RANDOM_RANGE)

// subject init
int init(List **list_A, List **list_B, int argc, char **argv);
int init_list(List **list, char *arg_str);
void parr_release(char **strs);
int my_notint(const char *str);
int check_intedge(const char *str);
int progress_cmp(const char *origin, const char *other);


// visual
int* build_number_array(size_t size);
int* build_number_order(int isbear, int max);
void set_node_index(List *list);
void reset_node_index_len(List *list, int len);
List *build_List(int *nums, size_t nums_size);
void stack_print(List *list_a, List *list_b);
void visual_print(List *list_a, List *list_b, int fd);
void clear_list(List **list);
void isErr(List *head, int len);
int isbull(List *head, int len);

// Quick Only
int *quick_inverse(int count, int pivots);