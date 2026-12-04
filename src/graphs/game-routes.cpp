#include <stdio.h>
#include <vector>

const int MAX_NODES = 100'000;
const int MOD = 1'000'000'007;

struct node {
  std::vector<int> adj;
  bool vis;
  int ways;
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
    for (auto v: nd[u].adj) {
      dfs(v);
      nd[u].ways = (nd[u].ways + nd[v].ways) % MOD;
    }
  }
}

void dfs_driver() {
  nd[n].ways = 1;
  nd[n].vis = 1;
  for (int u = 1; u <= n; u++) {
    dfs(u);
  }
}

int main() {
  read_graph();
  dfs_driver();
  printf("%d\n", nd[1].ways);

  return 0;
}
