#include <algorithm>
#include <queue>
#include <stdio.h>
#include <vector>

const int MAX_NODES = 100'000;
const int MAX_EDGES = 200'000;

struct disjoint_set_forest {
  int p[MAX_NODES + 1];

  void init(int n) {
    for (int u = 1; u <= n; u++) {
      p[u] = u;
    }
  }

  int find(int u) {
    return (p[u] == u)
      ? u
      : (p[u] = find(p[u]));
  }

  void unite(int u, int v) {
    u = find(u);
    v = find(v);
    if (u != v) {
      p[u] = v;
    }
  }

  bool connected(int u, int v) {
    return find(u) == find(v);
  }
};

struct node {
  std::vector<int> adj;
  int root; // cine ne-a descoperit
  int dist; // distanța de cel mai apropiat ghid
};

struct edge {
  int u, v, dist;
};

node nd[MAX_NODES + 1];
edge e[MAX_EDGES];
int guides[MAX_NODES], num_guides;
disjoint_set_forest dsf;
std::queue<int> q;
int n, num_edges, source, sink;

void read_data() {
  int m, u, v;

  scanf("%d %d %d", &n, &m, &num_guides);
  for (int i = 0; i < num_guides; i++) {
    scanf("%d", &guides[i]);
  }

  while (m--) {
    scanf("%d %d", &u, &v);
    nd[u].adj.push_back(v);
    nd[v].adj.push_back(u);
  }

  scanf("%d %d", &source, &sink);
}

void push_start_node(int u) {
  nd[u].dist = 0;
  nd[u].root = u;
  q.push(u);
}

void init_bfs() {
  for (int u = 1; u <= n; u++) {
    nd[u].root = 0;
  }

  push_start_node(sink); // în sursă există garantat un ghid
  for (int i = 0; i < num_guides; i++) {
    if (guides[i] != sink) {
      push_start_node(guides[i]);
    }
  }
}

void multi_source_bfs() {
  init_bfs();

  while (!q.empty()) {
    int u = q.front();
    q.pop();

    for (int v: nd[u].adj) {
      if (!nd[v].root) {
        nd[v].root = nd[u].root;
        nd[v].dist = 1 + nd[u].dist;
        q.push(v);
      }
    }
  }
}

void collect_inter_guide_edges() {
  for (int u = 1; u <= n; u++) {
    if (nd[u].root) {
      for (int v: nd[u].adj) {
        if ((u < v) && nd[v].root && (nd[u].root != nd[v].root)) {
          e[num_edges++] = { u, v, nd[u].dist + nd[v].dist + 1 };
        }
      }
    }
  }
}

void sort_edges_by_weight() {
  std::sort(e, e + num_edges, [](edge a, edge b) {
    return (a.dist < b.dist);
  });
}

int unite_guides() {
  dsf.init(n);

  int i = 0;
  while ((i < num_edges) && !dsf.connected(source, sink)) {
    dsf.unite(nd[e[i].u].root, nd[e[i].v].root);
    i++;
  }

  return dsf.connected(source, sink)
    ? e[i - 1].dist
    : -1;
}

int main() {
  read_data();
  multi_source_bfs();
  collect_inter_guide_edges();
  sort_edges_by_weight();
  int answer = unite_guides();
  printf("%d\n", answer);

  return 0;
}
