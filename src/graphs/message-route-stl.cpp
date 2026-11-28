#include <queue>
#include <stdio.h>
#include <vector>

const int MAX_NODES = 100'000;

struct node {
  std::vector<int> adj;
  int dist;
  int parent;
};

node nd[MAX_NODES + 1];
int n;

void read_data() {
  int m, u, v;

  scanf("%d %d", &n, &m);
  while (m--) {
    scanf("%d %d", &u, &v);
    nd[u].adj.push_back(v);
    nd[v].adj.push_back(u);
  }
}

void bfs() {
  // Explorează înapoi dinspre n ca să putem tipări calea iterativ.
  std::queue<int> q({n});

  while (!q.empty()) {
    int u = q.front();
    q.pop();
    for (int v: nd[u].adj) {
      if ((v != n) && !nd[v].dist) {
        nd[v].dist = 1 + nd[u].dist;
        nd[v].parent = u;
        q.push(v);
      }
    }
  }
}

void print_path() {
  if (!nd[1].dist) {
    printf("IMPOSSIBLE\n");
  } else {
    printf("%d\n", nd[1].dist + 1);
    int u = 1;
    while (u != n) {
      printf("%d ", u);
      u = nd[u].parent;
    }
    printf("%d\n", n);
  }
}

int main() {
  read_data();
  bfs();
  print_path();

  return 0;
}
