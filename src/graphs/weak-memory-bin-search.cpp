#include <queue>
#include <stdio.h>
#include <vector>

const int MAX_NODES = 100'000;
const int INFINITY = MAX_NODES + 1;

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
};

struct node {
  std::vector<int> adj;
  int root; // cine ne-a descoperit (ulterior unificat de DSF)
  int dist; // distanța de cel mai apropiat ghid
};

node nd[MAX_NODES + 1];
int guides[MAX_NODES], num_guides;
disjoint_set_forest dsf;
std::queue<int> q;
int n, source, sink;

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

void reset_bfs() {
  for (int u = 1; u <= n; u++) {
    nd[u].dist = INFINITY;
    nd[u].root = 0;
  }

  push_start_node(sink); // în sursă există garantat un ghid
  for (int i = 0; i < num_guides; i++) {
    if (guides[i] != sink) {
      push_start_node(guides[i]);
    }
  }
}

bool check_connectivity(int memory) {
  reset_bfs();
  dsf.init(n);

  while (!q.empty()) {
    int u = q.front();
    q.pop();

    for (int v: nd[u].adj) {
      if (nd[v].root) {
        int root_dist = nd[u].dist + nd[v].dist + 1;
        if (root_dist <= memory) {
          dsf.unite(nd[u].root, nd[v].root);
        }
      } else if (nd[u].dist < memory) {
        nd[v].root = nd[u].root;
        nd[v].dist = 1 + nd[u].dist;
        q.push(v);
      }
    }
  }

  return dsf.find(source) == dsf.find(sink);
}

// Caută ultimul 0 (imposibil).
int bin_search() {
  int lo = 0, hi = n; // [lo = imposibil, hi = posibil)
  while (hi - lo > 1) {
    int mid = (lo + hi) / 2;
    if (check_connectivity(mid)) {
      hi = mid;
    } else {
      lo = mid;
    }
  }

  return (lo == n - 1) ? -1 : (lo + 1);
}

int main() {
  read_data();
  int answer = bin_search();
  printf("%d\n", answer);

  return 0;
}
