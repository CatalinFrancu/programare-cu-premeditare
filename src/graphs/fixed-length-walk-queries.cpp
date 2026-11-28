#include <queue>
#include <stdio.h>
#include <vector>

const int MAX_NODES = 2'500;
const int MAX_QUERIES = 100'000;
const int INF = 1'000'000'001;

struct query {
  int v;
  int len;
  int orig_id;
};

struct node {
  std::vector<int> adj;
  std::vector<query> queries;
  int dist;
};

node nd[2 * MAX_NODES + 1];
bool answer[MAX_QUERIES];
int n, num_queries;

void read_data() {
  int m, u, v, len;

  scanf("%d %d %d", &n, &m, &num_queries);
  while (m--) {
    scanf("%d %d", &u, &v);
    nd[u].adj.push_back(v + n);
    nd[v].adj.push_back(u + n);
    nd[u + n].adj.push_back(v);
    nd[v + n].adj.push_back(u);
  }

  for (int i = 0; i < num_queries; i++) {
    scanf("%d %d %d", &u, &v, &len);
    nd[u].queries.push_back({v, len, i});
  }
}

void bfs(int start) {
  for (int u = 1; u <= 2 * n; u++) {
    nd[u].dist = INF;
  }
  nd[start].dist = 0;
  std::queue<int> q({start});

  while (!q.empty()) {
    int u = q.front();
    q.pop();
    for (int v: nd[u].adj) {
      if (nd[v].dist == INF) {
        nd[v].dist = 1 + nd[u].dist;
        q.push(v);
      }
    }
  }
}

void bfs_from_each_node() {
  for (int u = 1; u <= n; u++) {
    bfs(u);
    for (query q: nd[u].queries) {
      int dest = q.v + (q.len % 2) * n;
      answer[q.orig_id] = (nd[dest].dist <= q.len);
    }
  }
}

void write_answers() {
  for (int i = 0; i < num_queries; i++) {
    printf(answer[i] ? "YES\n" : "NO\n");
  }
}

int main() {
  read_data();
  bfs_from_each_node();
  write_answers();

  return 0;
}
