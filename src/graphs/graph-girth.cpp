#include <queue>
#include <stdio.h>
#include <vector>

const int MAX_NODES = 2'500;
const int INF = MAX_NODES + 1;

struct node {
  std::vector<int> adj;
  short dist;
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

// Returnează lungimea celui mai scurt ciclu care trece prin start. Este
// posibil ca ciclul să nu fie simplu.
int bfs(int start) {
  for (int u = 1; u <= n; u++) {
    nd[u].dist = INF;
  }
  nd[start].dist = 0;
  std::queue<int> q({start});

  // Notă: Nu ne oprim la primul ciclu detectat.
  int min_cycle = INF;
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    for (int v: nd[u].adj) {
      if (nd[v].dist == INF) {
        nd[v].dist = 1 + nd[u].dist;
        q.push(v);
      } else if (nd[v].dist >= nd[u].dist) { // previno refluxul
        int len = nd[u].dist + nd[v].dist + 1;
        min_cycle = std::min(min_cycle, len);
      }
    }
  }

  return min_cycle;
}

int bfs_from_each_node() {
  int min_len = INF;
  for (int u = 1; u <= n; u++) {
    min_len = std::min(min_len, bfs(u));
  }
  return min_len;
}

int main() {
  read_data();
  int min_len = bfs_from_each_node();
  printf("%d\n", (min_len == INF) ? -1 : min_len);

  return 0;
}
