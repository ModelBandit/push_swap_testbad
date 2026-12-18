
#include "../../my_std.h" // stack print
#include "../my_sort.h"
#include <stdio.h>

void find_center_node(List *list, int len, int list_count, List **list_arr)
{
    List *cur;
    int i = 0;
    int count;
    int target = len / (list_count + 1);

    cur = list;
    count = 0;
    while(i < len && count < list_count)
    {
        if(cur->index == target)
        {
            push_back(list_arr, create_node_plus(cur->num, cur->index));
            cur = list;
            i = 0;
            target += target;
            ++count;
        }
        else
            cur = cur->next;
        ++i;
    }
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
    return i;
}