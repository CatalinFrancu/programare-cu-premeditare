#include <stdio.h>
#include <vector>

const int MAX_NODES = 100'000;

struct node {
  std::vector<int> adj;
  bool vis;
  int dist;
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
      nd[u].dist = std::max(nd[u].dist, nd[v].dist);
    }
    if (nd[u].dist) {
      nd[u].dist++;
    }
  }
}

void dfs_driver() {
  nd[n].dist = 1;
  nd[n].vis = 1;
  for (int u = 1; u <= n; u++) {
    dfs(u);
  }
}

void write_path() {
  if (nd[1].dist == 0) {
    printf("IMPOSSIBLE\n");
  } else {
    printf("%d\n", nd[1].dist);
    int u = 1;
    while (u != n) {
      printf("%d ", u);
      int i = 0;
      while (nd[nd[u].adj[i]].dist != nd[u].dist - 1) {
        i++;
      }
      u = nd[u].adj[i];
    }
    printf("%d\n", n);
  }
}

int main() {
  read_graph();
  dfs_driver();
  write_path();

  return 0;
}
