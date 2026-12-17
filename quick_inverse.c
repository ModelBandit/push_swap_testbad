/*
 * my_quick(4).c 실험용 입력 생성기 (C99)
 * int *quick_inverse(int count, int pivots);
 *
 * 반환값은 1..count의 순열이며 build_List()에 그대로 전달한다.
 * build_List()가 배열을 free한다. 따로 사용하면 호출자가 free한다.
 * 잘못된 인자 또는 할당 실패 시 NULL. 전역 최적해를 보장하지 않는다.
 * 원래 DP와 같이 정순도 허용한다. 피벗이 count에 가까우면 정순일 수 있다.
 */
#include <stdint.h>
#include <stdlib.h>

typedef struct s_inverse
{
    size_t n, k, width;
    int64_t *cost, *group, *tail_cost;
    int *left, *tail, *choice;
} t_inverse;

/* 길이 m인 old 구간의 비용과 첫 피벗보다 작은 원소 수를 저장한다.
 * 정회전으로 크게 우회하지 않도록 왼쪽 크기를 절반 이하로 제한한다.
 * 왼쪽이 있으면 오른쪽 재귀는 기존 피벗을 최솟값으로 다시 방문한다. */
static void plan_old(t_inverse *p)
{
    if (p->width >= 2)
        p->cost[2] = 1;
    for (size_t m = 3; m <= p->width; ++m)
    {
        int64_t base = 2 * (int64_t)m + 1;
        p->cost[m] = base + p->cost[m - 1];
        for (size_t l = 1; l <= (m - 1) / 2; ++l)
        {
            size_t r = m - l;
            int64_t right = p->cost[r];
            if (r > 2)
                right = 2 * (int64_t)r + 1 + p->cost[r - 1];
            int64_t v = base + p->cost[l] + right;
            if (v < p->cost[m])
            {
                p->cost[m] = v;
                p->left[m] = (int)l;
            }
        }
    }
}

/* group[e]는 피벗 i개와 추가 원소 e개의 최소 구간 비용.
 * 구간 순서를 교환해도 합은 같다. 동률이면 가장 짧은 구간을
 * 먼저 선택하므로 첫 구간의 추가 원소는 e/i개 이하면 충분하다.
 * e를 큰 쪽부터 갱신하면 이전 행을 그대로 읽을 수 있다. */
static void plan_groups(t_inverse *p)
{
    for (size_t e = 0; e < p->width; ++e)
        p->group[e] = p->cost[e + 1] + (int64_t)e + 1;
    for (size_t i = 2; i <= p->k; ++i)
    {
        for (size_t e = p->width; e-- > 0; )
        {
            int64_t best = p->group[e] + 1;
            size_t pos = (i - 2) * p->width + e;
            for (size_t a = 1; a <= e / i; ++a)
            {
                int64_t v = p->group[e - a] + p->cost[a + 1]
                    + (int64_t)a + 1;
                if (v < best)
                {
                    best = v;
                    p->choice[pos] = (int)a;
                }
            }
            p->group[e] = best;
        }
    }
}

/* t는 다음 my_quick_part에 남길 꼬리 길이. */
static void plan_tail(t_inverse *p)
{
    for (size_t m = 1; m <= p->n; ++m)
    {
        if (m <= 2 || m < p->k)
        {
            p->tail_cost[m] = (m <= 2 ? 1 : 3) * (int64_t)m;
            continue;
        }
        p->tail_cost[m] = INT64_MAX;
        for (size_t t = 0; t <= m - p->k; ++t)
        {
            size_t e = m - t - p->k;
            size_t rot = 0;
            if (m != p->n)
                rot = (e <= m / 2) ? p->k + t : p->n - m;
            int64_t v = (int64_t)m + p->group[e] + (int64_t)rot
                + p->tail_cost[t];
            if (v < p->tail_cost[m])
            {
                p->tail_cost[m] = v;
                p->tail[m] = (int)t;
            }
        }
    }
}

/* 각 구간의 최댓값은 이미 앞쪽 피벗 자리에 썼으므로 생략한다. */
static void emit_old(const t_inverse *p, int *dst, size_t first,
                     size_t len, size_t pivot)
{
    if (!len)
        return;
    size_t l = (size_t)p->left[len];
    if (first + l == pivot)
        return;
    dst[0] = (int)(first + l);
    emit_old(p, dst + 1, first, l, pivot);
    emit_old(p, dst + 1 + l, first + l + 1, len - 1 - l, pivot);
}

static void build_input(const t_inverse *p, int *out)
{
    size_t m = p->n, first = 1;
    while (m >= p->k && m > 2)
    {
        size_t start = p->n - m;
        size_t e = m - (size_t)p->tail[m] - p->k;
        for (size_t i = p->k; i > 0; --i)
        {
            size_t a = (i == 1) ? e :
                (size_t)p->choice[(i - 2) * p->width + e];
            out[start + p->k - i] = (int)(first + a);
            e -= a;
            /* B가 LIFO이므로 구간 단위로 역순 배치한다. */
            if (a)
                emit_old(p, out + start + p->k + e, first, a + 1, first + a);
            first += a + 1;
        }
        m = (size_t)p->tail[m];
    }
    for (size_t i = p->n - m; i < p->n; ++i)
        out[i] = (int)(i + 1);
    /* HEAD 기준 순열을 이 프로젝트의 num_arr[] 순서로 바꾼다. */
    for (size_t i = 0; i < p->n / 2; ++i)
    {
        int tmp = out[i];
        out[i] = out[p->n - 1 - i];
        out[p->n - 1 - i] = tmp;
    }
}

int *quick_inverse(int count, int pivots)
{
    t_inverse p = {0};
    int *out = NULL;

    if (count < 1 || pivots < 1 || pivots > count)
        return NULL;
    p.n = (size_t)count;
    p.k = (size_t)pivots;
    p.width = p.n - p.k + 1;
    if (p.k > SIZE_MAX / sizeof(int) / p.width)
        return NULL;
    p.cost = calloc(p.width + 1, sizeof(*p.cost));
    p.group = calloc(p.width, sizeof(*p.group));
    p.tail_cost = calloc(p.n + 1, sizeof(*p.tail_cost));
    p.left = calloc(p.width + 1, sizeof(*p.left));
    p.tail = calloc(p.n + 1, sizeof(*p.tail));
    p.choice = calloc(p.k * p.width, sizeof(*p.choice));
    if (p.cost && p.group && p.tail_cost && p.left && p.tail && p.choice)
        out = calloc(p.n, sizeof(*out));
    if (out)
    {
        plan_old(&p);
        plan_groups(&p);
        plan_tail(&p);
        build_input(&p, out);
    }
    free(p.cost);
    free(p.group);
    free(p.tail_cost);
    free(p.left);
    free(p.tail);
    free(p.choice);
    return out;
}
