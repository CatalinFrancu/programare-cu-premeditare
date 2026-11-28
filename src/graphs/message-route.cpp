#include <stdio.h>

const int MAX_NODES = 100'000;
const int MAX_EDGES = 200'000;

struct edge {
  int v, next;
};

struct node {
  int adj;
  int dist;
  int parent;
};

struct queue {
  int v[MAX_NODES];
  int head, tail;

  void push(int u) {
    v[tail++] = u;
  }

  int pop() {
    return v[head++];
  }

  bool is_empty() {
    return head == tail;
  }
};

edge e[2 * MAX_EDGES + 1];
node nd[MAX_NODES + 1];
queue q;
int n;

void add_edge(int u, int v) {
  static int pos = 1;

  e[pos] = { v, nd[u].adj };
  nd[u].adj = pos++;
}

void read_data() {
  int m, u, v;

  scanf("%d %d", &n, &m);
  while (m--) {
    scanf("%d %d", &u, &v);
    add_edge(u, v);
    add_edge(v, u);
  }
}

void bfs() {
  // Explorează înapoi dinspre n ca să putem tipări calea iterativ.
  q.push(n);

  while (!q.is_empty()) {
    int u = q.pop();
    for (int ptr = nd[u].adj; ptr; ptr = e[ptr].next) {
      int v = e[ptr].v;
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
