diff --git a/main.c b/main.c
index 3138017..c5481ac 100644
--- a/main.c
+++ b/main.c
@@ -57,7 +57,7 @@ int main(int argc, char **argv)
     else
     {
         if(ft_strncmp(argv[1], "--simple", ft_strlen(argv[1])) == 0)
-            insert(&list_a, &list_b);
+            insertion_sort(&list_a, &list_b);
     }
     // 정렬상태 검사용
     stack_print(list_a, list_b);
diff --git a/sort/my_sort.h b/sort/my_sort.h
index 63f4a14..e53c66f 100644
--- a/sort/my_sort.h
+++ b/sort/my_sort.h
@@ -23,6 +23,8 @@ void selection(List **list_a);
 자리 만들고 꽂는게 특징
 */
 void insert(List **list_a, List **list_b);
+/* 삽입 정렬 v2: a에서 정렬된 자리를 찾아 꽂는 방식, --simple 용 */
+void insertion_sort(List **list_a, List **list_b);
 
 // complex
 /* 병합정렬
diff --git a/sort/simple_sort.c b/sort/simple_sort.c
index 4802ea5..ecd8f68 100644
--- a/sort/simple_sort.c
+++ b/sort/simple_sort.c
@@ -154,3 +154,134 @@ void selection(List **list_a)
     }
 }
 
+
+/* 삽입 정렬 v2 (insertion_sort)
+1. a에 3개만 남기고 전부 pb
+2. 남은 3개를 최대 2번의 명령으로 정렬
+3. b의 HEAD를 a에 꽂을 자리(자기보다 큰 값 중 가장 작은 값,
+   없으면 최솟값)를 ra/rra 중 짧은 쪽으로 HEAD에 올린 뒤 pa
+4. 마지막에 최솟값을 HEAD로 올림
+노드 하나 꽂을 때 회전은 최대 n/2번 -> 전체 명령 수 O(n^2)
+이미 정렬된 입력은 명령 0개
+*/
+
+static int	ins_at(List *head, int i)
+{
+	while (i-- > 0)
+		head = head->next;
+	return (head->num);
+}
+
+static int	ins_min_index(List *head)
+{
+	int	i;
+	int	best;
+	int	len;
+
+	i = 1;
+	best = 0;
+	len = count_node(head);
+	while (i < len)
+	{
+		if (count_compare() && ins_at(head, i) < ins_at(head, best))
+			best = i;
+		i++;
+	}
+	return (best);
+}
+
+/* v를 pa로 올렸을 때 a가 (원형으로) 정렬되려면
+HEAD에 와야 하는 노드의 위치: v보다 큰 값 중 가장 작은 값, 없으면 최솟값 */
+static int	ins_target_index(List *head, int v)
+{
+	int	i;
+	int	best;
+	int	len;
+
+	i = 0;
+	best = -1;
+	len = count_node(head);
+	while (i < len)
+	{
+		if (count_compare() && ins_at(head, i) > v
+			&& (best == -1 || ins_at(head, i) < ins_at(head, best)))
+			best = i;
+		i++;
+	}
+	if (best == -1)
+		return (ins_min_index(head));
+	return (best);
+}
+
+/* idx 위치의 노드를 HEAD로: 위쪽 절반이면 ra, 아래쪽 절반이면 rra */
+static void	ins_rotate_to_top(List **list_a, int idx)
+{
+	int	moves;
+	int	len;
+
+	len = count_node(*list_a);
+	if (idx <= len / 2)
+	{
+		moves = idx;
+		while (moves-- > 0)
+			print_with_rotate(list_a, "ra");
+		return ;
+	}
+	moves = len - idx;
+	while (moves-- > 0)
+		print_with_reverse_rotate(list_a, "rra");
+}
+
+/* 3개 정렬: 가장 큰 값을 TAIL로 보내고, 위 두 개가 뒤집혀 있으면 sa */
+static void	ins_sort_three(List **list_a)
+{
+	int	x;
+	int	y;
+	int	z;
+
+	x = (*list_a)->num;
+	y = (*list_a)->next->num;
+	z = (*list_a)->next->next->num;
+	if (x > y && x > z)
+		print_with_rotate(list_a, "ra");
+	else if (y > x && y > z)
+		print_with_reverse_rotate(list_a, "rra");
+	if ((*list_a)->num > (*list_a)->next->num)
+		print_with_swap(*list_a, "sa");
+}
+
+static int	ins_is_sorted(List *head)
+{
+	List	*cur;
+
+	if (head == NULL)
+		return (1);
+	cur = head;
+	while (cur->next != head)
+	{
+		if (cur->num > cur->next->num)
+			return (0);
+		cur = cur->next;
+	}
+	return (1);
+}
+
+void	insertion_sort(List **list_a, List **list_b)
+{
+	if (count_node(*list_a) < 2 || ins_is_sorted(*list_a))
+		return ;
+	if (count_node(*list_a) == 2)
+	{
+		print_with_swap(*list_a, "sa");
+		return ;
+	}
+	while (count_node(*list_a) > 3)
+		print_with_push(list_b, list_a, "pb");
+	ins_sort_three(list_a);
+	while (*list_b != NULL)
+	{
+		ins_rotate_to_top(list_a, ins_target_index(*list_a, (*list_b)->num));
+		print_with_push(list_a, list_b, "pa");
+	}
+	ins_rotate_to_top(list_a, ins_min_index(*list_a));
+}
