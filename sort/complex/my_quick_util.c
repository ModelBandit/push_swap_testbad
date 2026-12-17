
#include "../../my_std.h" // stack print
#include "../my_sort.h"
#include <stdio.h>

List *find_center_node(List *list, int len, int list_count)
{
    List *cur;
    List *list_arr = (List*)malloc(sizeof(List) * list_count);
    int count;
    int target = len / (list_count + 1);

    cur = list;
    count = 0;
    while(count < list_count)
    {
        if(cur->index == target)
        {
            target += target;
            list_arr->num = cur->num;
            list_arr->index = cur->index;
            ++count;
            ++list_arr;
        }
        cur = cur->next;
    }
    return --list_arr;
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