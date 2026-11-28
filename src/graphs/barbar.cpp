#include <deque>
#include <stdio.h>

const int MAX_N = 1'000;
const int INFINITY = MAX_N * MAX_N + 1;
const int NUM_DIRS = 4;
const int DIR[NUM_DIRS][2] = { {-1, 0}, {0, -1}, {1, 0}, {0, 1} };

struct coord {
  int r, c;
};

struct cell {
  bool wall;
  bool dragon;
  bool vis;  // vizitat de BFS-ul barbarului
  int ddist; // distanța pînă la cel mai apropiat dragon
};

cell a[MAX_N + 2][MAX_N + 2]; // bordare pe toate direcțiile
std::deque<coord> q;
coord source, sink;
int nr, nc;

void read_data() {
  FILE* f = fopen("barbar.in", "r");
  fscanf(f, "%d %d ", &nr, &nc);
  for (int r = 1; r <= nr; r++) {
    for (int c = 1; c <= nc; c++) {
      switch (fgetc(f)) {
        case '*': a[r][c].wall = true; break;
        case 'D': a[r][c].dragon = true; break;
        case 'I': source = {r, c}; break;
        case 'O': sink = {r, c}; break;
      }
    }
    fgetc(f);
  }

  fclose(f);
}

void pad_matrix() {
  for (int r = 1; r <= nr; r++) {
    a[r][0].wall = a[r][nc + 1].wall = true;
    a[r][0].vis = a[r][nc + 1].vis = true;
  }
  for (int c = 1; c <= nc; c++) {
    a[0][c].wall = a[nr + 1][c].wall = true;
    a[0][c].vis = a[nr + 1][c].vis = true;
  }
}

void dragon_bfs() {
  for (int r = 1; r <= nr; r++) {
    for (int c = 1; c <= nc; c++) {
      if (a[r][c].dragon) {
        q.push_back({r, c});
      } else {
        a[r][c].ddist = INFINITY;
      }
    }
  }

  while (!q.empty()) {
    auto [r, c] = q.front();
    q.pop_front();

    for (int d = 0; d < NUM_DIRS; d++) {
      int r2 = r + DIR[d][0], c2 = c + DIR[d][1];
      if (!a[r2][c2].wall && (a[r2][c2].ddist == INFINITY)) {
        a[r2][c2].ddist = a[r][c].ddist + 1;
        q.push_back({r2, c2});
      }
    }
  }
}

int barbarian_bfs() {
  int ddist = std::min(a[source.r][source.c].ddist,
                       a[sink.r][sink.c].ddist);
  q.push_back(source);

  while (!q.empty() && !a[sink.r][sink.c].vis) {
    auto [r, c] = q.front();
    q.pop_front();
    if (a[r][c].ddist < ddist) {
      ddist = a[r][c].ddist;
    }

    for (int d = 0; d < NUM_DIRS; d++) {
      int r2 = r + DIR[d][0], c2 = c + DIR[d][1];

      if (!a[r2][c2].vis && !a[r2][c2].wall) {
        a[r2][c2].vis = true;
        if (a[r2][c2].ddist >= ddist) {
          q.push_front({r2, c2});
        } else {
          q.push_back({r2, c2});
        }
      }
    }
  }

  return ddist;
}

void write_answer(int answer) {
  FILE* f = fopen("barbar.out", "w");
  fprintf(f, "%d\n", answer ? answer : -1);
  fclose(f);
}

int main() {
  read_data();
  pad_matrix();
  dragon_bfs();
  int answer = barbarian_bfs();
  write_answer(answer);

  return 0;
}
