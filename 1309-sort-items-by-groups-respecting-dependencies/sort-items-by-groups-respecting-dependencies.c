
/**
 * Note: The returned array must be malloced.
 * The caller is responsible for freeing it.
 */

#include <stdlib.h>
#include <string.h>

typedef struct {
    int *data;
    int size;
    int capacity;
} Vector;

void init(Vector *v) {
    v->size = 0;
    v->capacity = 4;
    v->data = malloc(v->capacity * sizeof(int));
}

void push(Vector *v, int x) {
    if (v->size == v->capacity) {
        v->capacity *= 2;
        v->data = realloc(v->data, v->capacity * sizeof(int));
    }
    v->data[v->size++] = x;
}

void freeVector(Vector *v) {
    free(v->data);
}

// Kahn's algorithm for topological sorting.
// Returns number of processed nodes.
int topoSort(
    Vector *graph,
    int *indegree,
    int *nodes,
    int nodeCount,
    int *result
) {
    int *queue = malloc(nodeCount * sizeof(int));

    int front = 0, rear = 0;
    
    for (int i = 0; i < nodeCount; i++) {
        int u = nodes[i];

        if (indegree[u] == 0) {
            queue[rear++] = u;
        }
    }

    int count = 0;

    while (front < rear) {
        int u = queue[front++];

        result[count++] = u;

        for (int i = 0; i < graph[u].size; i++) {
            int v = graph[u].data[i];

            indegree[v]--;

            if (indegree[v] == 0) {
                queue[rear++] = v;
            }
        }
    }

    free(queue);
    return count;
}

int* sortItems(
    int n,
    int m,
    int* group,
    int groupSize,
    int** beforeItems,
    int beforeItemsSize,
    int* beforeItemsColSize,
    int* returnSize
) {
    *returnSize = 0;

    // Step 1: Assign unique groups to ungrouped items.

    int groupCount = m;

    for (int i = 0; i < n; i++) {
        if (group[i] == -1) {
            group[i] = groupCount++;
        }
    }

    // Step 2: Initialize graphs.

    Vector *itemGraph = malloc(n * sizeof(Vector));
    Vector *groupGraph = malloc(groupCount * sizeof(Vector));

    for (int i = 0; i < n; i++)
        init(&itemGraph[i]);

    for (int i = 0; i < groupCount; i++)
        init(&groupGraph[i]);

    int *itemIndegree = calloc(n, sizeof(int));
    int *groupIndegree = calloc(groupCount, sizeof(int));

    // Step 3: Build graphs.

    for (int v = 0; v < n; v++) {
        for (int j = 0; j < beforeItemsColSize[v]; j++) {

            int u = beforeItems[v][j];

            // Item dependency: u -> v
            push(&itemGraph[u], v);
            itemIndegree[v]++;

            // Group dependency.
            if (group[u] != group[v]) {
                push(&groupGraph[group[u]], group[v]);
                groupIndegree[group[v]]++;
            }
        }
    }

    // Step 4: Topologically sort groups.

    int *groupNodes = malloc(groupCount * sizeof(int));
    int *groupOrder = malloc(groupCount * sizeof(int));

    for (int i = 0; i < groupCount; i++)
        groupNodes[i] = i;

    int sortedGroups = topoSort(
        groupGraph,
        groupIndegree,
        groupNodes,
        groupCount,
        groupOrder
    );

    if (sortedGroups != groupCount) {
        *returnSize = 0;
        goto cleanup;
    }

    // Step 5: Collect items belonging to each group.

    Vector *members = malloc(groupCount * sizeof(Vector));

    for (int i = 0; i < groupCount; i++)
        init(&members[i]);

    for (int i = 0; i < n; i++)
        push(&members[group[i]], i);

    // Step 6: Sort items within each group.

    int *answer = malloc(n * sizeof(int));
    int answerIndex = 0;

    int *localOrder = malloc(n * sizeof(int));

    for (int i = 0; i < groupCount; i++) {

        int g = groupOrder[i];

        int count = members[g].size;

        if (count == 0)
            continue;

        // Build a temporary indegree array for this group.
        int *localIndegree = calloc(n, sizeof(int));

        for (int j = 0; j < count; j++) {
            int u = members[g].data[j];

            for (int k = 0; k < itemGraph[u].size; k++) {
                int v = itemGraph[u].data[k];

                if (group[v] == g)
                    localIndegree[v]++;
            }
        }

        // Topological sort only this group's items.

        int sortedItems = topoSort(
            itemGraph,
            localIndegree,
            members[g].data,
            count,
            localOrder
        );

        free(localIndegree);

        // Cycle inside the group.
        if (sortedItems != count) {
            free(localOrder);
            free(answer);

            for (int j = 0; j < groupCount; j++)
                freeVector(&members[j]);

            free(members);
            goto cleanup;
        }

        // Append sorted items to final answer.
        for (int j = 0; j < sortedItems; j++)
            answer[answerIndex++] = localOrder[j];
    }

    free(localOrder);

    for (int i = 0; i < groupCount; i++)
        freeVector(&members[i]);

    free(members);

    *returnSize = answerIndex;

    // Cleanup graphs and auxiliary arrays.
    for (int i = 0; i < n; i++)
        freeVector(&itemGraph[i]);

    for (int i = 0; i < groupCount; i++)
        freeVector(&groupGraph[i]);

    free(itemGraph);
    free(groupGraph);
    free(itemIndegree);
    free(groupIndegree);
    free(groupNodes);
    free(groupOrder);

    return answer;

cleanup:

    for (int i = 0; i < n; i++)
        freeVector(&itemGraph[i]);

    for (int i = 0; i < groupCount; i++)
        freeVector(&groupGraph[i]);

    free(itemGraph);
    free(groupGraph);
    free(itemIndegree);
    free(groupIndegree);
    free(groupNodes);
    free(groupOrder);

    return NULL;
}
