/* navgrid.h 0.1.0 | C99 | MIT | one scratch record per cell */
#ifndef SRKTNC_NAVGRID_H
#define SRKTNC_NAVGRID_H
#include <limits.h>

typedef struct ng_cell {
  int distance, parent, closed;
  int priority, slot, heap;
} ng_cell;
typedef enum ng_method { NG_ASTAR, NG_DIJKSTRA, NG_JUMP, NG_FLOW } ng_method;
typedef struct ng_grid {
  int width, height;
  const unsigned char *walls;
} ng_grid;

static inline int ng_neighbor(ng_grid g, int i, int dir) {
  if (i < 0)
    return -1;
  switch (dir) {
  case 0:
    if (i % g.width == 0)
      return -1;
    --i;
    break;
  case 1:
    if (i % g.width == g.width - 1)
      return -1;
    ++i;
    break;
  case 2:
    if (i < g.width)
      return -1;
    i -= g.width;
    break;
  default:
    if (i >= g.width * (g.height - 1))
      return -1;
    i += g.width;
  }
  return g.walls[i] ? -1 : i;
}
static inline int ng_precedes(const ng_cell *s, int a, int b) {
  return s[a].priority < s[b].priority ||
         (s[a].priority == s[b].priority && s[a].distance > s[b].distance);
}
static inline void ng_place(ng_cell *s, int slot, int id) {
  s[slot].heap = id;
  s[id].slot = slot;
}
static inline int ng_taxicab(ng_grid g, int a, int b) {
  int x = a % g.width - b % g.width, y = a / g.width - b / g.width;
  return (x < 0 ? -x : x) + (y < 0 ? -y : y);
}
/* Four-way JPS with vertical-first symmetry breaking. Only skip horizontal
   positions when a vertical turn could equally have happened one cell earlier.
 */
static inline int ng_jump(ng_grid g, int pos, int dir, int goal) {
  for (;;) {
    int v = ng_neighbor(g, pos, dir);
    if (v < 0 || dir >= 2 || v % g.width == goal % g.width)
      return v;
    for (int side = 2; side < 4; side++)
      if (ng_neighbor(g, v, side) >= 0 && ng_neighbor(g, pos, side) < 0)
        return v;
    pos = v;
  }
}
/* Row-major cell ids. Returns step count, -1 unreachable, -2 invalid input.
   Flow mode fills the whole reachable field starting at the goal. */
static inline int ng_search(ng_grid g, int start, int goal, ng_method mode,
                            ng_cell *s) {
  if (!s || !g.walls || g.width < 1 || g.height < 1 ||
      g.width > INT_MAX / 3 / g.height || (unsigned)mode > NG_FLOW)
    return -2;
  int n = g.width * g.height;
  if (start < 0 || goal < 0 || start >= n || goal >= n || g.walls[start] ||
      g.walls[goal])
    return -2;
  for (int i = 0; i < n; i++) {
    s[i].parent = s[i].slot = s[i].distance = -1;
    s[i].closed = 0;
  }
  int root = mode == NG_FLOW ? goal : start;
  s[root].distance = s[root].priority = 0;
  ng_place(s, 0, root);
  int size = 1;
  while (size) {
    int u = s[0].heap, last = s[--size].heap, idx = 0;
    if (size) {
      while (idx * 2 + 1 < size) {
        int c = idx * 2 + 1;
        if (c + 1 < size && ng_precedes(s, s[c + 1].heap, s[c].heap))
          ++c;
        if (!ng_precedes(s, s[c].heap, last))
          break;
        ng_place(s, idx, s[c].heap);
        idx = c;
      }
      ng_place(s, idx, last);
    }
    s[u].closed = 1;
    if (mode != NG_FLOW && u == goal)
      return s[u].distance;
    for (int dir = 0; dir < 4; dir++) {
      int v =
          mode == NG_JUMP ? ng_jump(g, u, dir, goal) : ng_neighbor(g, u, dir);
      if (v < 0 || s[v].closed)
        continue;
      int dist = s[u].distance + ng_taxicab(g, u, v);
      if (s[v].distance >= 0 && dist >= s[v].distance)
        continue;
      s[v].parent = u;
      s[v].distance = dist;
      s[v].priority =
          dist +
          ((mode == NG_ASTAR || mode == NG_JUMP) ? ng_taxicab(g, v, goal) : 0);
      idx = s[v].slot < 0 ? size++ : s[v].slot;
      while (idx && ng_precedes(s, v, s[(idx - 1) / 2].heap)) {
        ng_place(s, idx, s[(idx - 1) / 2].heap);
        idx = (idx - 1) / 2;
      }
      ng_place(s, idx, v);
    }
  }
  return mode == NG_FLOW ? s[start].distance : -1;
}
#endif
