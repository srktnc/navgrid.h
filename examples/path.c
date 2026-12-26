#include "navgrid.h"
#include <stdio.h>
int main(void) {
  unsigned char blocked[9] = {0, 1, 0, 0, 1, 0, 0, 0, 0};
  ng_grid map = {3, 3, blocked};
  ng_cell scratch[9];
  int steps = ng_search(map, 0, 2, NG_FLOW, scratch);
  if (steps != 6)
    return 1;
  for (int i = 0; i != -1; i = scratch[i].parent)
    printf("%d ", i);
  puts("");
  return 0;
}
