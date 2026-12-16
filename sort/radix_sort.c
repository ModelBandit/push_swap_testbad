#include "my_sort.h"

/* 기수 정렬 (radix_sort, LSD 2진수)
1. 값을 순위(0 ~ n-1)로 바꿔둠. 그래서 음수도 신경 안 써도 되고
   필요한 비트 수는 log2(n)개뿐 (100개 -> 7비트, 500개 -> 9비트)
2. 가장 낮은 비트부터 한 비트씩:
   a의 n개를 하나씩 보면서 그 비트가 0이면 pb, 1이면 ra
   그 다음 b에 있는 걸 전부 pa로 올림
   (비트 순서를 유지하는 안정 정렬이라 비트를 다 돌면 오름차순)
3. 한 비트가 끝날 때마다 이미 정렬됐으면 바로 멈춤
4. 3개 이하는 직접 정렬
5. 끝나면 순위를 원래 값으로 되돌림
한 비트에 2n번 이하로 움직이고 비트는 log n개 -> 전체 명령 수 O(n log n)
이미 정렬된 입력은 명령 0개
*/

static int	rx_size(List *head)
{
	List	*cur;
	int		n;

	if (!head)
		return (0);
	n = 1;
	cur = head->next;
	while (cur != head)
	{
		n++;
		cur = cur->next;
	}
	return (n);
}

/* HEAD부터 n개가 오름차순이면 1 */
static int	rx_sorted(List *head, int n)
{
	while (n-- > 1)
	{
		if (head->num > head->next->num)
			return (0);
		head = head->next;
	}
	return (1);
}

/* 각 노드 값을 순위로 바꾸고, 순위 -> 원래 값 표를 돌려줌 */
static int	*rx_to_rank(List *head, int n)
{
	int		*vals;
	int		*table;
	List	*cur;
	int		i;
	int		j;

	vals = malloc(sizeof(int) * n);
	table = malloc(sizeof(int) * n);
	if (!vals || !table)
		return (free(vals), free(table), NULL);
	cur = head;
	i = -1;
	while (++i < n)
	{
		vals[i] = cur->num;
		cur = cur->next;
	}
	i = -1;
	while (++i < n)
	{
		cur->num = 0;
		j = -1;
		while (++j < n)
			if (vals[j] < vals[i])
				cur->num++;
		table[cur->num] = vals[i];
		cur = cur->next;
	}
	return (free(vals), table);
}

static void	rx_from_rank(List *head, int *table, int n)
{
	while (n-- > 0)
	{
		head->num = table[head->num];
		head = head->next;
	}
}

/* a 전체가 3개일 때 */
static void	rx_sort_three(List **list_a)
{
	int	x;
	int	y;
	int	z;

	x = (*list_a)->num;
	y = (*list_a)->next->num;
	z = (*list_a)->next->next->num;
	if (x > y && x > z)
		print_with_rotate(list_a, "ra");
	else if (y > x && y > z)
		print_with_reverse_rotate(list_a, "rra");
	if ((*list_a)->num > (*list_a)->next->num)
		print_with_swap(*list_a, "sa");
}

/* bit번째 비트로 한 번 나누고 다시 합침 */
static void	rx_pass(List **list_a, List **list_b, int n, int bit)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (((*list_a)->num >> bit) & 1)
			print_with_rotate(list_a, "ra");
		else
			print_with_push(list_b, list_a, "pb");
		i++;
	}
	while (*list_b)
		print_with_push(list_a, list_b, "pa");
}

void	radix_sort(List **list_a, List **list_b)
{
	int	*table;
	int	n;
	int	bit;

	n = rx_size(*list_a);
	if (n < 2 || rx_sorted(*list_a, n))
		return ;
	if (n == 2)
		return (print_with_swap(*list_a, "sa"));
	table = rx_to_rank(*list_a, n);
	if (!table)
		return ;
	if (n == 3)
		rx_sort_three(list_a);
	bit = 0;
	while (!rx_sorted(*list_a, n))
		rx_pass(list_a, list_b, n, bit++);
	rx_from_rank(*list_a, table, n);
	free(table);
}
