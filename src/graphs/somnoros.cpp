#include <bitset>
#include <stdio.h>
#include <vector>

const int MAX_NODES = 50'000;

struct node {
  std::vector<int> adj;
  std::bitset<MAX_NODES + 1> reach;
  bool vis;
};

node nd[MAX_NODES + 1];
int n;

void read_graph() {
  int num_edges, u, v;

  scanf("%d %d", &n, &num_edges);
  while (num_edges--) {
    scanf("%d %d", &u, &v);
    nd[u].adj.push_back(v);
  }
}

void dfs(int u) {
  if (!nd[u].vis) {
    nd[u].vis = true;
    nd[u].reach.set(u);
    for (auto v: nd[u].adj) {
      dfs(v);
      nd[u].reach |= nd[v].reach;
    }
  }
}

void dfs_driver() {
  for (int u = 1; u <= n; u++) {
    dfs(u);
  }
}

void answer_queries() {
  int num_queries, u, v;
  scanf("%d", &num_queries);

  while (num_queries--) {
    scanf("%d %d", &u, &v);
    printf("%d\n", (int)nd[u].reach[v]);
  }
}

int main() {
  read_graph();
  dfs_driver();
  answer_queries();

  return 0;
}
