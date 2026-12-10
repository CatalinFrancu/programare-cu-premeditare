#include <stdio.h>

const int MAX_NODES = 300'001;
const int OP_ADD_NODE = 1;

struct node {
  int depth;
  int supply;
  int cost;
  int parent;
  int jump;
};

struct purchase {
  int amount;
  long long cost;
};

node nd[MAX_NODES];
int num_queries;

int min(int x, int y) {
  return (x < y) ? x : y;
}

void create_node_zero() {
  scanf("%d %d %d", &num_queries, &nd[0].supply, &nd[0].cost);
  nd[0].depth = 1;
}

void read_node(int u) {
  scanf("%d %d %d", &nd[u].parent, &nd[u].supply, &nd[u].cost);
  int p = nd[u].parent, p2 = nd[p].jump, p3 = nd[p2].jump;
  bool equal = (nd[p2].depth - nd[p].depth == nd[p3].depth - nd[p2].depth);
  nd[u].depth = 1 + nd[p].depth;
  nd[u].jump = equal ? p3 : p;
}

int topmost_non_empty(int u) {
  while (u && nd[nd[u].parent].supply) {
    u = nd[nd[u].jump].supply ? nd[u].jump : nd[u].parent;
  }
  return u;
}

purchase buy_from_path(int u, int demand) {
  purchase p = { 0, 0 };

  while (demand && nd[u].supply) {
    int v = topmost_non_empty(u);
    int bought = min(demand, nd[v].supply);
    demand -= bought;
    nd[v].supply -= bought;
    p.amount += bought;
    p.cost += (long long)bought * nd[v].cost;
  }

  return p;
}

void buy_gold() {
  int u, demand;
  scanf("%d %d", &u, &demand);
  purchase p = buy_from_path(u, demand);
  printf("%d %lld\n", p.amount, p.cost);
  fflush(stdout);
}

void process_queries() {
  for (int q = 1; q <= num_queries; q++) {
    int type;
    scanf("%d", &type);
    if (type == OP_ADD_NODE) {
      read_node(q);
    } else {
      buy_gold();
    }
  }
}

int main() {
  create_node_zero();
  process_queries();

  return 0;
}
