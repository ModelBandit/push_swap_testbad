#include "my_sort.h"

/* 선택 정렬 (selection_sort)
1. a에서 가장 작은 값을 고르고, ra/rra 중 짧은 쪽으로 HEAD에 올린 뒤 pb
2. a가 3개 남거나 이미 정렬되면 멈춤
3. 남은 a(2~3개)를 최대 2번의 명령으로 정렬
4. b를 전부 pa (b에는 큰 값이 HEAD에 있으니 작은 값이 마지막에 a의 HEAD로 감)
최솟값 하나 올릴 때 회전은 최대 n/2번 -> 전체 명령 수 O(n^2)
이미 정렬된 입력은 명령 0개
*/

static int	sel_sorted(List *head)
{
	int	len;

	len = count_node(head);
	while (len-- > 1)
	{
		if (head->num > head->next->num)
			return (0);
		head = head->next;
	}
	return (1);
}

static int	sel_min_index(List *head)
{
	int	i;
	int	idx;
	int	min;
	int	len;

	len = count_node(head);
	min = head->num;
	idx = 0;
	i = 0;
	while (i < len)
	{
		if (head->num < min)
		{
			min = head->num;
			idx = i;
		}
		head = head->next;
		i++;
	}
	return (idx);
}

static void	sel_min_to_top(List **list_a)
{
	int	idx;
	int	len;

	idx = sel_min_index(*list_a);
	len = count_node(*list_a);
	if (idx <= len / 2)
	{
		while (idx-- > 0)
			print_with_rotate(list_a, "ra");
	}
	else
	{
		while (idx++ < len)
			print_with_reverse_rotate(list_a, "rra");
	}
}

static void	sel_sort_three(List **list_a)
{
	int	x;
	int	y;
	int	z;

	if (count_node(*list_a) == 2 && (*list_a)->num > (*list_a)->next->num)
		print_with_swap(*list_a, "sa");
	if (count_node(*list_a) != 3)
		return ;
	x = (*list_a)->num;
	y = (*list_a)->next->num;
	z = (*list_a)->next->next->num;
	if ((x > y && y < z && x < z) || (x > y && y > z)
		|| (x < y && y > z && x < z))
		print_with_swap(*list_a, "sa");
	x = (*list_a)->num;
	y = (*list_a)->next->num;
	if (x > y)
		print_with_rotate(list_a, "ra");
	else if (y > (*list_a)->next->next->num)
		print_with_reverse_rotate(list_a, "rra");
}

void	selection_sort(List **list_a, List **list_b)
{
	if (*list_a == NULL || sel_sorted(*list_a))
		return ;
	while (count_node(*list_a) > 3)
	{
		sel_min_to_top(list_a);
		if (sel_sorted(*list_a))
			break ;
		print_with_push(list_b, list_a, "pb");
	}
	sel_sort_three(list_a);
	while (*list_b != NULL)
		print_with_push(list_a, list_b, "pa");
}
