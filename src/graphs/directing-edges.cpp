#include <queue>
#include <stdio.h>
#include <vector>

const int MAX_NODES = 200'000;
const int MAX_EDGES = 200'000;
const int UNDIRECTED = 0;
const int DIRECTED = 1;

struct node {
  std::vector<int> adj;
  int in_degree;
  int ord; // ordinea în sortarea topologică
};

struct edge {
  int type, u, v;
};

node nd[MAX_NODES + 1];
edge e[MAX_EDGES];
std::queue<int> q;
int n, m;

void read_data() {
  scanf("%d %d", &n, &m);
  for (int u = 1; u <= n; u++) {
    nd[u].adj.clear();
    nd[u].in_degree = 0;
  }

  for (int i = 0; i < m; i++) {
    scanf("%d %d %d", &e[i].type, &e[i].u, &e[i].v);
    if (e[i].type == DIRECTED) {
      nd[e[i].u].adj.push_back(e[i].v);
      nd[e[i].v].in_degree++;
    }
  }
}

bool kahn() {
  for (int u = 1; u <= n; u++) {
    if (!nd[u].in_degree) {
      q.push(u);
    }
  }

  int pos = 0;
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    nd[u].ord = pos++;
    for (auto v: nd[u].adj) {
      if (!--nd[v].in_degree) {
        q.push(v);
      }
    }
  }

  return (pos == n);
}

void write_edges() {
  for (int i = 0; i < m; i++) {
    bool rev = (nd[e[i].u].ord > nd[e[i].v].ord);
    if ((e[i].type == UNDIRECTED) && rev) {
      std::swap(e[i].u, e[i].v);
    }
    printf("%d %d\n", e[i].u, e[i].v);
  }
}

void run_test() {
  read_data();
  if (kahn()) {
    printf("YES\n");
    write_edges();
  } else {
    printf("NO\n");
  }
}

int main() {
  int num_tests;
  scanf("%d", &num_tests);
  while (num_tests--) {
    run_test();
  }

  return 0;
}
