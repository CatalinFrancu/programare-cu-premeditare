// Mai lentă decît versiunea în baza 9, dar folosește sub 3 MB.
#include <queue>
#include <stdio.h>

const int SIZE = 3;
const int BASE = SIZE * SIZE;
const int FACT[BASE] = { 1, 1, 2, 6, 24, 120, 720, 5'040, 40'320, };
const int NINE_FACT = 362'880;
const int DEST_RANK = 0;

struct state {
  unsigned char p[10]; // permutarea
  int rank;

  void rerank() {
    rank = 0;
    int mask = 0;

    for (int i = 0; i < BASE; i++) {
      int bit = 1 << p[BASE - 1 - i];
      int cnt = __builtin_popcount(mask & (bit - 1));
      mask |= bit;
      rank += cnt * FACT[i];
    }
  }

  void swap(int i, int j) {
    std::swap(p[i], p[j]);
    rerank();
  }
};

char dist[NINE_FACT];
std::queue<state> q;
state src;

void read_data() {
  for (int i = 0; i < BASE; i++) {
    int digit;
    scanf("%d", &digit);
    src.p[i] = digit - '1';
  }
  src.rerank();
}

// Interschimbă cifrele i și j în state și pune în coadă noua stare (dacă nu
// am vizitat-o deja).
void move(state s, int i, int j) {
  int orig_dist = dist[s.rank];
  s.swap(i, j);
  if (!dist[s.rank]) {
    dist[s.rank] = orig_dist + 1;
    q.push(s);
  }
}

void bfs() {
  dist[src.rank] = 1; // Începînd cu 1, pentru că 0 înseamnă „neexplorat”.
  q.push(src);

  while (!dist[DEST_RANK]) {
    state s = q.front();
    q.pop();

    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE - 1; j++) {
        move(s, SIZE * i + j, SIZE * i + j + 1);
        move(s, SIZE * j + i, SIZE * j + SIZE + i);
      }
    }
  }
}

int main() {
  read_data();
  bfs();
  printf("%d\n", dist[DEST_RANK] - 1);

  return 0;
}
