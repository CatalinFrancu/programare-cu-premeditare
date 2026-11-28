// Folosește circa 48 MB de memorie pentru bitsetul de vizitare.
#include <bitset>
#include <queue>
#include <stdio.h>

const int SIZE = 3;
const int BASE = SIZE * SIZE;
const int DEST = 381'367'044; // 876'543'210 în baza 9
const int POW9[BASE] = {
  1, 9, 81, 729, 6561, 59'049, 531'441, 4'782'969, 43'046'721,
};
#define state first
#define dist second

std::bitset<DEST + 1> seen;
std::queue<std::pair<int, int>> q;
int src;

void read_data() {
  for (int i = 0; i < BASE; i++) {
    int digit;
    scanf("%d", &digit);
    src += (digit - 1) * POW9[i];
  }
}

// Interschimbă cifrele i și j în state și pune în coadă noua stare (dacă nu
// am vizitat-o deja).
void move(int state, int i, int j, int dist) {
  int di = state / POW9[i] % BASE;
  int dj = state / POW9[j] % BASE;
  state += (dj - di) * POW9[i];
  state += (di - dj) * POW9[j];
  if (!seen[state]) {
    seen.set(state);
    q.push({state, dist});
  }
}

int bfs() {
  seen.set(src);
  q.push({src, 0});

  while (q.front().state != DEST) {
    auto [state, dist] = q.front();
    q.pop();

    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE - 1; j++) {
        move(state, SIZE * i + j, SIZE * i + j + 1, dist + 1);
        move(state, SIZE * j + i, SIZE * j + SIZE + i, dist + 1);
      }
    }
  }

  return q.front().dist;
}

int main() {
  read_data();
  int dist = bfs();
  printf("%d\n", dist);

  return 0;
}
