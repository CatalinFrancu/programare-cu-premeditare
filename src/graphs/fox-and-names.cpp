#include <stdio.h>
#include <string.h>

const int MAX_LENGTH = 100;
const int SIGMA = 26;

bool before[SIGMA][SIGMA]; // matricea de adiacență
int in_deg[SIGMA];         // grade la intrare
int q[SIGMA];              // coada BFS
char sol[SIGMA + 1];       // soluția

bool process_word_pair(char* prev, char* s) {
  int i = 0;
  while (s[i] && (s[i] == prev[i])) {
    i++;
  }

  if (prev[i] && !s[i]) {
    return false;
  }

  if (prev[i] && s[i]) {
    int pc = prev[i] - 'a', sc = s[i] - 'a';
    in_deg[sc] += !before[pc][sc];
    before[pc][sc] = true;
  }
  return true;
}

bool read_data() {
  char s[MAX_LENGTH + 1], prev[MAX_LENGTH + 1];
  int n;
  bool good = true;
  scanf("%d %s", &n, prev);

  while (--n) {
    scanf("%s", s);
    good &= process_word_pair(prev, s);
    strcpy(prev, s);
  }

  return good;
}

bool kahn() {
  int head = 0, tail = 0;
  for (int u = 0; u < SIGMA; u++) {
    if (!in_deg[u]) {
      q[tail++] = u;
    }
  }

  while (head != tail) {
    sol[head] = q[head] + 'a';
    int u = q[head++];
    for (int v = 0; v < SIGMA; v++) {
      if (before[u][v]) {
        if (!--in_deg[v]) {
          q[tail++] = v;
        }
      }
    }
  }

  return (head == SIGMA);
}

int main() {
  bool feasible = read_data() && kahn();
  puts(feasible ? sol : "Impossible");

  return 0;
}
