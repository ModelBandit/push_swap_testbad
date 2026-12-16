#include "my_sort.h"

/* 퀵 정렬 (quick_sort)
1. 값을 순위(0 ~ n-1)로 바꿔둠. 그래서 각 구간의 피봇은 항상 진짜 중간값
2. a의 위쪽 len개 중 작은 절반을 pb, 나머지는 ra로 넘김
   (a 전체가 아니면 넘긴 만큼 rra로 되돌림)
3. a에 남은 큰 절반을 같은 방식으로 정렬하고,
   b로 간 작은 절반은 큰 절반을 pa로 올리며 다시 나눔
4. 3개 이하가 되면 직접 정렬
5. 끝나면 순위를 원래 값으로 되돌림
한 단계에 len번 정도 움직이고 단계는 log n개 -> 전체 명령 수 O(n log n)
이미 정렬된 입력은 명령 0개
*/

static void	qs_b(List **list_a, List **list_b, int len);

/* 위쪽 len개가 HEAD부터 오름차순이면 1 */
static int	qs_sorted_top(List *head, int len)
{
	while (len-- > 1)
	{
		if (head->num > head->next->num)
			return (0);
		head = head->next;
	}
	return (1);
}

static int	qs_min_top(List *head, int len)
{
	int	min;

	min = head->num;
	while (len-- > 0)
	{
		if (head->num < min)
			min = head->num;
		head = head->next;
	}
	return (min);
}

/* 각 값을 순위로 바꾸고, sorted[순위] = 원래 값 표를 돌려줌 */
static int	*qs_to_rank(List *head, int n)
{
	int		*vals;
	int		*sorted;
	int		i;
	int		j;
	List	*cur;

	vals = malloc(sizeof(int) * n);
	sorted = malloc(sizeof(int) * n);
	if (vals == NULL || sorted == NULL)
		return (free(vals), free(sorted), NULL);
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
		sorted[cur->num] = vals[i];
		cur = cur->next;
	}
	return (free(vals), sorted);
}

static void	qs_from_rank(List *head, int *sorted, int n)
{
	while (n-- > 0)
	{
		head->num = sorted[head->num];
		head = head->next;
	}
}

/* a의 위쪽 len개(3개 이하)만 정렬. 아래쪽 노드는 건드리지 않음 */
static void	qs_sort_top_a(List **list_a, int len)
{
	int	whole;

	whole = (len == count_node(*list_a));
	while (!qs_sorted_top(*list_a, len))
	{
		if ((*list_a)->num > (*list_a)->next->num)
			print_with_swap(*list_a, "sa");
		else if (whole)
			print_with_reverse_rotate(list_a, "rra");
		else
		{
			print_with_rotate(list_a, "ra");
			print_with_swap(*list_a, "sa");
			print_with_reverse_rotate(list_a, "rra");
		}
	}
}

/* a의 위쪽 len개 중 작은 절반(len / 2개)을 b로 보냄. 보낸 수 반환 */
static int	qs_split_a(List **list_a, List **list_b, int len)
{
	int	pivot;
	int	pushed;
	int	rot;
	int	whole;

	whole = (len == count_node(*list_a));
	pivot = qs_min_top(*list_a, len) + len / 2;
	pushed = 0;
	rot = 0;
	while (pushed < len / 2)
	{
		if ((*list_a)->num < pivot && ++pushed)
			print_with_push(list_b, list_a, "pb");
		else if (++rot)
			print_with_rotate(list_a, "ra");
	}
	while (!whole && rot-- > 0)
		print_with_reverse_rotate(list_a, "rra");
	return (pushed);
}

/* b의 위쪽 len개 중 큰 절반(len - len / 2개)을 a로 보냄. 보낸 수 반환 */
static int	qs_split_b(List **list_a, List **list_b, int len)
{
	int	pivot;
	int	pushed;
	int	rot;
	int	whole;

	whole = (len == count_node(*list_b));
	pivot = qs_min_top(*list_b, len) + len / 2;
	pushed = 0;
	rot = 0;
	while (pushed < len - len / 2)
	{
		if ((*list_b)->num >= pivot && ++pushed)
			print_with_push(list_a, list_b, "pa");
		else if (++rot)
			print_with_rotate(list_b, "rb");
	}
	while (!whole && rot-- > 0)
		print_with_reverse_rotate(list_b, "rrb");
	return (pushed);
}

/* a의 위쪽 len개를 제자리에서 오름차순으로 */
static void	qs_a(List **list_a, List **list_b, int len)
{
	int	pushed;

	if (len <= 1 || qs_sorted_top(*list_a, len))
		return ;
	if (len <= 3)
	{
		qs_sort_top_a(list_a, len);
		return ;
	}
	pushed = qs_split_a(list_a, list_b, len);
	qs_a(list_a, list_b, len - pushed);
	qs_b(list_a, list_b, pushed);
}

/* b의 위쪽 len개를 정렬된 채로 a 위에 올림 */
static void	qs_b(List **list_a, List **list_b, int len)
{
	int	pushed;
	int	i;

	if (len <= 0)
		return ;
	if (len <= 3)
	{
		if (len >= 2 && (*list_b)->num < (*list_b)->next->num)
			print_with_swap(*list_b, "sb");
		i = 0;
		while (i++ < len)
			print_with_push(list_a, list_b, "pa");
		qs_sort_top_a(list_a, len);
		return ;
	}
	pushed = qs_split_b(list_a, list_b, len);
	qs_a(list_a, list_b, pushed);
	qs_b(list_a, list_b, len - pushed);
}

void	quick_sort(List **list_a, List **list_b)
{
	int	*sorted;
	int	n;

	n = count_node(*list_a);
	if (n <= 1 || qs_sorted_top(*list_a, n))
		return ;
	sorted = qs_to_rank(*list_a, n);
	if (sorted == NULL)
		return ;
	qs_a(list_a, list_b, n);
	qs_from_rank(*list_a, sorted, n);
	free(sorted);
}
