#include "my_std.h"
#include <stdio.h>

// 받은 인자의 크기만큼 배열반환
int* build_number_array(size_t size)
{
    int *nums = malloc(sizeof(int) * size);
    
    // 랜덤값 추가
    for(size_t i = 0; i < size; ++i)
    {
        // rand 반환값이 0 ~ 2147483647. modulo로 RANGE에 맞춰주고 0 기준으로 음수 표현도 가능하게 RANGE계산 추가
        nums[i] = RAND_VALUE;
    }

    // 중복검사
    for(size_t i = 0; i < size - 1; ++i)
    {
        for(size_t j = i + 1; j < size; ++j)
        {
            if(nums[i] == nums[j])
            {
                nums[i] = RAND_VALUE; // 또 겹치면 뭐 안타까운거지
                i = 0;
                j = 0;
            }
        }
    }

    return nums;
}

int* build_number_order(int isbear, int max)
{
    int *nums = (int*)malloc(sizeof(int) * max);
    if(isbear)
    for(int i = 0; i < max; ++i)
    {
        nums[i] = i;
    }
    else
    for(int i = 0; i < max; ++i)
    {
        nums[i] = max - i;
    }

    return nums;
}

// int 배열을 받아서 list생성 후 int 배열을 해제
List *build_List(int *nums, size_t nums_size)
{
    List *list = NULL;
    for(size_t i = 0; i < nums_size; ++i)
    {
        push_back(&list, create_node(nums[i]));
    }

    free(nums);
    return list;
}

void set_node_index(List *list)
{
    List *cur_i = list;
    List *cur_j = list;
    int len = count_node(list);

    for(int i = 0; i < len; ++i)
    {
        cur_j = list;
        for(int j = 0; j < len; ++j)
        {
            if(cur_i->num > cur_j->num)
                ++cur_j->index;
            cur_j = cur_j->next;
        }
        cur_i = cur_i->next;
    }
}
void reset_node_index_len(List *list, int len)
{
    List *cur_i = list;
    List *cur_j = list;

    for(int i = 0; i < len; ++i)
    {
        cur_i->index = 1;
        cur_i = cur_i->next;
    }

    cur_i = list;   
    for(int i = 0; i < len; ++i)
    {
        cur_j = list;
        for(int j = 0; j < len; ++j)
        {
            if(cur_i->num > cur_j->num)
                ++cur_j->index;
            cur_j = cur_j->next;
        }
        cur_i = cur_i->next;
    }
}

void stack_print(List *list_a, List *list_b)
{
    List *cur_a = NULL;
    List *cur_b = NULL;
    int len_a = 0;
    int len_b = 0;
    int i = 0;
    int max = 0;
    
    // system("clear");
    if(list_a != NULL)
    {
        cur_a = list_a;
        while(cur_a->prev != list_a)
        {
            ++len_a;
            cur_a = cur_a->prev;
        }
        cur_a = list_a;
    }
    if(list_b != NULL)
    {
        cur_b = list_b;
        while(cur_b->prev != list_b)
        {
            ++len_b;
            cur_b = cur_b->prev;
        }
        cur_b = list_b;
    }
    printf("\n");

    if(len_a > len_b)
    {
        i = len_a;
        max = len_a;
    }
    else
    {
        i = len_b;
        max = len_b;
    }

    while(i >= 0)
    {
        if(list_a != NULL && i <= len_a)
        {
            printf("[%5d]", cur_a->num);
            cur_a = cur_a->next;
        }
        else
        {
            printf("%7s", "");
        }
        if(list_b != NULL && i <= len_b)
        {
            printf("[%5d]", cur_b->num);
            cur_b = cur_b->next;
        }
        else
        {
            printf("%7s", "");
        }
        if(i == max)
        {
            printf(" - %s", "HEAD");
        }
        else if(i == 0)
        {
            printf(" - %s", "TAIL");
        }
        printf("\n");
        --i;
    }

    printf(" %5s ", "a");
    printf(" %5s ", "b");
    printf("\n");
}

// 그냥 출력용으로 막찍은 함수
void visual_print(List *list_a, List *list_b, int fd)
{
    List *cur_a = list_a;
    List *cur_b = list_b;
    int i = 0;

    ft_putstr_fd("\e[43m", fd);
    while(cur_a != NULL && cur_a->next != list_a)
    {
        ft_putstr_fd("                                ", fd);
        cur_a = cur_a->next;
    }
    ft_putendl_fd("\e[0m", fd);
    cur_a = list_a;

    ft_putstr_fd("stack A:\t", fd);
    while(cur_a != NULL && cur_a->next != list_a)
    {
        ft_putchar_fd('(', fd);
        ft_putnbr_fd(i++, fd);
        ft_putchar_fd(')', fd);
        ft_putnbr_fd(cur_a->num, fd);
        ft_putstr_fd("\t│\t", fd);
        cur_a = cur_a->next;
    }
    if(cur_a != NULL)
    {
        ft_putchar_fd('(', fd);
        ft_putnbr_fd(i, fd);
        ft_putchar_fd(')', fd);
        ft_putnbr_fd(cur_a->num, fd);
    }
    ft_putchar_fd('\n', fd);

    i = 0;
    ft_putstr_fd("stack B:\t", fd);
    while(cur_b != NULL && cur_b->next != list_b)
    {
        ft_putchar_fd('(', fd);
        ft_putnbr_fd(i++, fd);
        ft_putchar_fd(')', fd);
        ft_putnbr_fd(cur_b->num, fd);
        ft_putstr_fd("\t│\t", fd);
        cur_b = cur_b->next;
    }
    if(cur_b != NULL)
    {
        ft_putchar_fd('(', fd);
        ft_putnbr_fd(i, fd);
        ft_putchar_fd(')', fd);
        ft_putnbr_fd(cur_b->num, fd);
    }
    ft_putchar_fd('\n', fd);

    cur_a = list_a;
    ft_putstr_fd("\e[43m", fd);
    while(cur_a != NULL && cur_a->next != list_a)
    {
        ft_putstr_fd("                                ", fd);
        cur_a = cur_a->next;
    }
    ft_putendl_fd("\e[0m", fd);
}

// 리스트 메모리 해제
void clear_list(List **list)
{
    if(list == NULL || *list == NULL)
        return;
        
    List *cur= (*list);
    while(cur->next != (*list))
    {
        cur = cur->next;
        free(cur);
    }
    free(*list);
    *list = NULL;
}

void isErr(List *head, int len)
{
    List *cur = head;
    int i = 0;
    while(i < len - 1)
    {
        if(cur->num > cur->next->num)
        {
            printf("ERR\n");
            exit(EXIT_FAILURE);
        }
        cur = cur->next;
        ++i;
    }
}
int isbull(List *head, int len)
{
    List *cur = head;
    int i = 0;
    while(i < len - 1)
    {
        if(cur->num > cur->next->num)
        {
            return 1;
        }
        cur = cur->next;
        ++i;
    }
    return 0;
}