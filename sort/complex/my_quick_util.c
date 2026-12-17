
#include "../../my_std.h" // stack print
#include "../my_sort.h"
#include <stdio.h>

int find_center_node(List *list, int len)
{
    List *cur;
    int i;

    cur = list;
    i = 0;
    while(i < len)
    {
        if(cur->index == len / 2)
            return i;
        cur = cur->next;
    }
    return -1;
}