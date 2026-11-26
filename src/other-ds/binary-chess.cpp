#include <algorithm>
#include <stdio.h>

const int MAX_N = 200'000;
const int MOD = 1'000'000'007;

struct disjoint_set_forest {
  int p[MAX_N];
  int cnt;

  void init(int n) {
    for (int u = 0; u < n; u++) {
      p[u] = u;
    }
    cnt = n;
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
      p[v] = u;
      cnt--;
    }
  }
};

disjoint_set_forest dsf;

struct coords {
  int row, col;
  int id;
};

coords p[MAX_N];
int n;

void read_data() {
  int ignored;
  scanf("%d %d %d", &ignored, &ignored, &n);
  for (int i = 0; i < n; i++) {
    scanf("%d %d", &p[i].row, &p[i].col);
    p[i].id = i;
  }
}

bool cmp1(coords a, coords b) {
  return a.row < b.row;
}

bool cmp2(coords a, coords b) {
  return a.col < b.col;
}

bool cmp3(coords a, coords b) {
  return a.row + a.col < b.row + b.col;
}

bool cmp4(coords a, coords b) {
  return a.row - a.col < b.row - b.col;
}

void unite(bool (*cmp)(coords, coords)) {
  std::sort(p, p + n, cmp);
  for (int i = 1; i < n; i++) {
    if (!cmp(p[i - 1], p[i])) {
      dsf.unite(p[i - 1].id, p[i].id);
    }
  }
}

void unite_four_directions() {
  dsf.init(n);
  unite(cmp1);
  unite(cmp2);
  unite(cmp3);
  unite(cmp4);
}

int pow2(int k) {
  int result = 1;
  while (k--) {
    result = 2 * result % MOD;
  }
  return result;
}

int main() {
  read_data();
  unite_four_directions();
  printf("%d\n", pow2(dsf.cnt));

  return 0;
}
