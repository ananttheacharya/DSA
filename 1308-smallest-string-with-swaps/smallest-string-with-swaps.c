
int parent[100001];
int rankArr[100001];

int find(int x) {
    if (parent[x] != x)
        parent[x] = find(parent[x]);

    return parent[x];
}

void unionSet(int a, int b) {
    int rootA = find(a);
    int rootB = find(b);

    if (rootA == rootB)
        return;

    if (rankArr[rootA] < rankArr[rootB]) {
        parent[rootA] = rootB;
    }
    else if (rankArr[rootA] > rankArr[rootB]) {
        parent[rootB] = rootA;
    }
    else {
        parent[rootB] = rootA;
        rankArr[rootA]++;
    }
}

char* smallestStringWithSwaps(char* s, int** pairs,
                              int pairsSize, int* pairsColSize) {

    int n = strlen(s);

    // Initialize DSU
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rankArr[i] = 0;
    }

    // Merge connected indices
    for (int i = 0; i < pairsSize; i++) {
        unionSet(pairs[i][0], pairs[i][1]);
    }

    // Frequency of characters in each component
    int freq[100001][26] = {0};

    for (int i = 0; i < n; i++) {
        int root = find(i);
        freq[root][s[i] - 'a']++;
    }

    // Construct lexicographically smallest string
    int nextChar[100001] = {0};

    for (int i = 0; i < n; i++) {
        int root = find(i);

        while (nextChar[root] < 26 &&
               freq[root][nextChar[root]] == 0) {
            nextChar[root]++;
        }

        s[i] = 'a' + nextChar[root];
        freq[root][nextChar[root]]--;
    }

    return s;
}
