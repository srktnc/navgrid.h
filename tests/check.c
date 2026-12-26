#include "navgrid.h"
#include <stdio.h>
#include <stdlib.h>
int main(void) {
  unsigned char walls[120];
  ng_cell s[120];
  ng_grid g = {12, 10, walls};
  if (ng_search(g, -1, 119, NG_FLOW, s) != -2)
    return 1;
  unsigned seed = 7;
  for (int k = 0; k < 6000; k++) {
    for (int i = 0; i < 120; i++) {
      seed = seed * 1664525u + 1013904223u;
      walls[i] = (seed >> 24) < (unsigned)(k % 160);
    }
    int a = k % 120, b = (k * 37 + 19) % 120;
    walls[a] = walls[b] = 0;
    int queue[120] = {a}, d[120], tail = 1;
    for (int i = 0; i < 120; i++)
      d[i] = -1;
    d[a] = 0;
    for (int h = 0; h < tail; h++) {
      int u = queue[h];
      for (int v = 0; v < 120; v++)
        if (d[v] < 0 && !walls[v] &&
            abs(v % 12 - u % 12) + abs(v / 12 - u / 12) == 1) {
          queue[tail++] = v;
          d[v] = d[u] + 1;
        }
    }
    for (int m = 0; m <= 3; m++)
      if (ng_search(g, a, b, (ng_method)m, s) != d[b]) {
        fprintf(stderr, "grid %d mode %d\n", k, m);
        return 1;
      }
  }
  walls[0] = 0;
  if (ng_search(g, 0, 0, NG_JUMP, s) != 0)
    return 1;
  puts("6000 grids matched independent BFS");
}
