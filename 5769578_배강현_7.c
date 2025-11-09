#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

// ------------------ 기본 설정 ------------------
#define V 10    // 정점 개수
#define E 20    // 간선 개수
// **수정**: 배열 크기를 컴파일 시간에 확정하기 위해 상수 매크로로 정의
#define POSSIBLE_COUNT (V * (V - 1) / 2) // 45

typedef struct AdjNode {
    int v;
    struct AdjNode* next;
} AdjNode;

AdjNode* adj[V];

// ------------------ 그래프 관련 함수 ------------------
void add_edge(int a, int b) {
    AdjNode* n1 = malloc(sizeof(AdjNode));
    AdjNode* n2 = malloc(sizeof(AdjNode));
    if (!n1 || !n2) {
        fprintf(stderr, "[Error] Memory allocation failed in add_edge.\n");
        exit(1);
    }

    n1->v = b; n1->next = adj[a]; adj[a] = n1;
    n2->v = a; n2->next = adj[b]; adj[b] = n2;
}

void free_graph() {
    for (int i = 0; i < V; ++i) {
        AdjNode* p = adj[i];
        while (p) {
            AdjNode* tmp = p;
            p = p->next;
            free(tmp);
        }
        adj[i] = NULL;
    }
}

void print_graph() {
    printf("===== Graph adjacency list =====\n");
    for (int i = 0; i < V; ++i) {
        printf("%2d: ", i);
        for (AdjNode* p = adj[i]; p; p = p->next)
            printf("%d -> ", p->v);
        printf("NULL\n");
    }
}

// ------------------ BFS 최단경로 ------------------
int bfs_path(int s, int t, int parent[]) {
    
    int* visited = calloc(V, sizeof(int));
    int* queue = malloc(V * sizeof(int));
    if (!visited || !queue) {
        fprintf(stderr, "[Error] Memory allocation failed in BFS.\n");
        // 부분 할당 해제 처리
        if (visited) free(visited);
        if (queue) free(queue);
        return 0;
    }

    for (int i = 0; i < V; ++i) parent[i] = -1;

    int front = 0, back = 0;
    queue[back++] = s;
    visited[s] = 1;

    int found = 0;
    while (front < back) {
        int u = queue[front++];
        if (u == t) { found = 1; break; }
        for (AdjNode* p = adj[u]; p; p = p->next) {
            int w = p->v;
            if (!visited[w]) {
                visited[w] = 1;
                parent[w] = u;
                queue[back++] = w;
            }
        }
    }

    free(visited);
    free(queue);
    return found;
}

// ------------------ 메인 ------------------
int main() {
    srand((unsigned int)time(NULL));

    for (int i = 0; i < V; ++i) adj[i] = NULL;

    // **수정**: possible_count를 로컬 변수로 계산하지 않고,
    // 전역 상수 매크로 POSSIBLE_COUNT를 사용합니다.
    const int possible_count = POSSIBLE_COUNT;
    int possible[POSSIBLE_COUNT][2]; // 배열 크기가 상수 표현식으로 확정됨!

    int idx = 0;
    for (int i = 0; i < V; ++i)
        for (int j = i + 1; j < V; ++j)
            possible[idx][0] = i, possible[idx++][1] = j;

    // Fisher-Yates Shuffle 로직은 그대로 유지
    for (int i = possible_count - 1; i > 0; --i) {
        int r = rand() % (i + 1);
        int t0 = possible[i][0], t1 = possible[i][1];
        possible[i][0] = possible[r][0];
        possible[i][1] = possible[r][1];
        possible[r][0] = t0;
        possible[r][1] = t1;
    }

    if (E > possible_count) {
        fprintf(stderr, "[Error] E=%d > possible edges=%d (V=%d)\n", E, possible_count, V);
        return 1;
    }

    for (int i = 0; i < E; ++i)
        add_edge(possible[i][0], possible[i][1]);

    print_graph();

    printf("\n===== All-pairs shortest paths =====\n\n");

    int parent[V];
    for (int i = 0; i < V; ++i) {
        for (int j = i + 1; j < V; ++j) {
            printf("Pair %2d - %2d: ", i, j);

            if (!bfs_path(i, j, parent)) {
                printf("No path\n");
                continue;
            }

            int path[V], plen = 0, cur = j;
            while (cur != -1 && plen < V) {
                path[plen++] = cur;
                if (cur == i) break;
                cur = parent[cur];
            }

            printf("distance=%d, path=", plen - 1);
            for (int k = plen - 1; k >= 0; --k)
                printf(k ? "%d -> " : "%d", path[k]);
            printf("\n");
        }
    }

    free_graph();
    return 0;
}