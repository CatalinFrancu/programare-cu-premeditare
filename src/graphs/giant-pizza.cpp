#include <stack>
#include <stdio.h>
#include <vector>

const int MAX_N = 100'000;

struct node {
  std::vector<int> adj;
  int time_in;
  int low;
  int comp_id;
  bool on_stack;
};

node nd[2 * MAX_N];
bool take_comp[2 * MAX_N + 1];
std::stack<int> st;
int n;
bool impossible;

int yes(int u) {
  return 2 * u;
}

int no(int u) {
  return 2 * u + 1;
}

int neg(int u) {
  return u ^ 1;
}

void add_or(int u, int v) {
  nd[neg(u)].adj.push_back(v);
  nd[neg(v)].adj.push_back(u);
}

void read_data() {
  int constraints, u, v;
  char sgn_u, sgn_v;
  scanf("%d %d ", &constraints, &n);
  while (constraints--) {
    scanf("%c %d %c %d ", &sgn_u, &u, &sgn_v, &v);
    u--;
    v--;
    u = (sgn_u == '+') ? yes(u) : no(u);
    v = (sgn_v == '+') ? yes(v) : no(v);
    add_or(u, v);
  }
}

void pop_scc(int last) {
  static int comp_id = 0;
  comp_id++;
  take_comp[comp_id] = true;

  int v;
  do {
    v = st.top();
    st.pop();
    nd[v].comp_id = comp_id;
    nd[v].on_stack = false;

    int pair_comp = nd[neg(v)].comp_id;
    impossible |= (pair_comp == comp_id);
    if (pair_comp && take_comp[pair_comp]) {
      take_comp[comp_id] = false;
    }
  } while (v != last);
}

void dfs(int u) {
  static int time = 0;
  nd[u].time_in = nd[u].low = ++time;
  nd[u].on_stack = true;
  st.push(u);

  for (auto v: nd[u].adj) {
    if (!nd[v].time_in) {
      dfs(v);
      nd[u].low = std::min(nd[u].low, nd[v].low);
    } else if (nd[v].on_stack) {
      nd[u].low = std::min(nd[u].low, nd[v].time_in);
    }
  }

  if (nd[u].low == nd[u].time_in) {
    pop_scc(u);
  }
}

void tarjan_scc() {
  for (int u = 0; u < 2 * n; u++) {
    if (!nd[u].time_in) {
      dfs(u);
    }
  }
}

void write_solution() {
  if (impossible) {
    printf("IMPOSSIBLE\n");
  } else {
    for (int u = 0; u < n; u++) {
      bool take = take_comp[nd[yes(u)].comp_id];
      printf("%c ", take ? '+' : '-');
    }
    printf("\n");
  }
}

int main() {
  read_data();
  tarjan_scc();
  write_solution();

  return 0;
}
