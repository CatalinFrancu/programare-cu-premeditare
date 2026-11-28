#include <stdio.h>

const int MAX_N = 1'000;

struct coord {
  short row, col;

  friend bool operator ==(coord a, coord b) {
    return (a.row == b.row) && (a.col == b.col);
  }
};

struct cell {
  int dist;
  coord parent;
  bool clear;
};

struct queue {
  coord v[MAX_N * MAX_N];
  int head, tail;

  void push(coord c) {
    v[tail++] = c;
  }

  coord pop() {
    return v[head++];
  }

  bool is_empty() {
    return head == tail;
  }
};

cell mat[MAX_N + 2][MAX_N + 2];
coord start, end;
queue q;
int nr, nc;

void read_data() {
  scanf("%d %d ", &nr, &nc);
  for (short r = 1; r <= nr; r++) {
    for (short c = 1; c <= nc; c++) {
      char ch = getchar();
      mat[r][c].clear = (ch != '#');
      if (ch == 'A') {
        start = {r, c};
      } else if (ch == 'B') {
        end = {r, c};
      }
    }
    getchar(); // \n
  }
}

void explore(coord at, coord from) {
  cell& c = mat[at.row][at.col];
  if (c.clear && !c.dist) {
    c.dist = 1 + mat[from.row][from.col].dist;
    c.parent = from;
    q.push(at);
  }
}

void bfs() {
  // Decalează distanțele cu 1 astfel ca 0 să însemne „neexplorat”.
  q.push(end);
  mat[end.row][end.col].dist = 1;

  while (!q.is_empty()) {
    coord at = q.pop();
    explore({(short)(at.row - 1), at.col}, at);
    explore({at.row, (short)(at.col - 1)}, at);
    explore({(short)(at.row + 1), at.col}, at);
    explore({at.row, (short)(at.col + 1)}, at);
  }
}

char get_dir(coord a, coord b) {
  if (b.row == a.row + 1) {
    return 'D';
  } else if (b.row == a.row - 1) {
    return 'U';
  } else if (b.col == a.col + 1) {
    return 'R';
  } else {
    return 'L';
  }
}

void print_path() {
  if (!mat[start.row][start.col].dist) {
    printf("NO\n");
  } else {
    printf("YES\n%d\n", mat[start.row][start.col].dist - 1);
    coord c = start;
    while (c != end) {
      coord p = mat[c.row][c.col].parent;
      putchar(get_dir(c, p));
      c = p;
    }
    printf("\n");
  }
}

int main() {
  read_data();
  bfs();
  print_path();

  return 0;
}
