
#include "../../my_std.h" // stack print
#include "../my_sort.h"
#include <stdio.h>

int find_center_node(List *list, int len, int *index)
{
    List *cur;
    int i;
    int target = len / 2;
    if(len % 2 == 1)
        ++target;

    cur = list;
    i = 0;
    while(i < len)
    {
        if(cur->index == target)
        {
            *index = cur->index;
            return cur->num;
        }
        cur = cur->next;
        ++i;
    }
    return -1;
}


int seek_center_node(List *list, int index, int len)
{
    List *cur;
    int i;

    cur = list;
    i = 0;
    while(i < len)
    {
        if(cur->index == index)
        {
            if(i > len / 2)
                return i - len;
            else
                return i;
        }
        cur = cur->next;
        ++i;
    }
    return 0;
}