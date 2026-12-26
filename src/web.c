#include "navgrid.h"
enum { WIDTH = 36, HEIGHT = 20, COUNT = WIDTH * HEIGHT };
static unsigned char walls[COUNT];
static ng_cell cells[COUNT];
int search(int mode, int start, int end) {
  ng_grid g = {WIDTH, HEIGHT, walls};
  return ng_search(g, start, end, (ng_method)mode, cells);
}
void wall(int i, int value) {
  if ((unsigned)i < COUNT)
    walls[i] = value != 0;
}
int parent(int i) { return (unsigned)i < COUNT ? cells[i].parent : -1; }
int visited(int i) { return (unsigned)i < COUNT && cells[i].closed; }
