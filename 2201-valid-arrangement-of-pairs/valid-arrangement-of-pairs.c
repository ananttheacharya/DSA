
#include <stdlib.h>

int cmp(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

int binarySearch(int *arr, int n, int target) {
    int l = 0, r = n - 1;

    while (l <= r) {
        int mid = l + (r - l) / 2;

        if (arr[mid] == target)
            return mid;
        else if (arr[mid] < target)
            l = mid + 1;
        else
            r = mid - 1;
    }

    return -1;
}

int** validArrangement(int** pairs, int pairsSize,
                       int* pairsColSize,
                       int* returnSize,
                       int** returnColumnSizes) {

    int n = pairsSize;

    // Coordinate compression
    int *values = malloc(2 * n * sizeof(int));

    for (int i = 0; i < n; i++) {
        values[2 * i] = pairs[i][0];
        values[2 * i + 1] = pairs[i][1];
    }

    qsort(values, 2 * n, sizeof(int), cmp);

    int V = 0;

    for (int i = 0; i < 2 * n; i++) {
        if (i == 0 || values[i] != values[i - 1])
            values[V++] = values[i];
    }

    // Graph representation using adjacency lists
    int *head = malloc(V * sizeof(int));
    int *in = calloc(V, sizeof(int));
    int *out = calloc(V, sizeof(int));

    int *to = malloc(n * sizeof(int));
    int *next = malloc(n * sizeof(int));

    for (int i = 0; i < V; i++)
        head[i] = -1;

    // Build directed graph
    for (int i = 0; i < n; i++) {
        int u = binarySearch(values, V, pairs[i][0]);
        int v = binarySearch(values, V, pairs[i][1]);

        to[i] = v;
        next[i] = head[u];
        head[u] = i;

        out[u]++;
        in[v]++;
    }

    // Find Eulerian path starting vertex
    int start = -1;

    for (int i = 0; i < V; i++) {
        if (out[i] - in[i] == 1) {
            start = i;
            break;
        }
    }

    // Eulerian circuit case
    if (start == -1) {
        for (int i = 0; i < V; i++) {
            if (out[i] > 0) {
                start = i;
                break;
            }
        }
    }

    // Iterative Hierholzer's algorithm
    int *stackV = malloc((n + 1) * sizeof(int));
    int *stackE = malloc((n + 1) * sizeof(int));
    int *result = malloc(n * sizeof(int));

    int top = 0;
    int count = 0;

    stackV[top] = start;
    stackE[top] = -1;

    while (top >= 0) {
        int u = stackV[top];

        if (head[u] != -1) {
            int e = head[u];

            head[u] = next[e];

            top++;
            stackV[top] = to[e];
            stackE[top] = e;
        }
        else {
            int e = stackE[top];
            top--;

            if (e != -1)
                result[count++] = e;
        }
    }

    // Construct answer in reverse traversal order
    int **ans = malloc(n * sizeof(int *));
    *returnColumnSizes = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        int edge = result[n - 1 - i];

        ans[i] = malloc(2 * sizeof(int));

        ans[i][0] = pairs[edge][0];
        ans[i][1] = pairs[edge][1];

        (*returnColumnSizes)[i] = 2;
    }

    *returnSize = n;

    free(values);
    free(head);
    free(in);
    free(out);
    free(to);
    free(next);
    free(stackV);
    free(stackE);
    free(result);

    return ans;
}
