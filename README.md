# navgrid.h

[![CI](https://github.com/srktnc/navgrid.h/actions/workflows/ci.yml/badge.svg)](https://github.com/srktnc/navgrid.h/actions/workflows/ci.yml) · **[Interactive demo](https://srktnc.github.io/navgrid.h/)** · [Download](https://github.com/srktnc/navgrid.h/releases/latest) · [MIT](LICENSE)

Compare A*, Dijkstra, jump point search and flow fields on a four-way grid.

## Package installation

With [Homebrew](https://github.com/srktnc/homebrew-packages#homebrew), review the [formula](https://github.com/srktnc/homebrew-packages/blob/main/Formula/navgrid.rb) before trusting it.

```sh
brew tap srktnc/packages
brew trust --formula srktnc/packages/navgrid
brew install srktnc/packages/navgrid
```

Use the include directory at `$(brew --prefix srktnc/packages/navgrid)/include`.

## Try a route

Copy `navgrid.h` to your include path. Set nonzero wall bytes for blocked cells. Keep one scratch record per cell.

```c
#include "navgrid.h"
unsigned char walls[9] = {0,1,0, 0,1,0, 0,0,0};
ng_grid grid = {3, 3, walls};
ng_cell state[9];
int steps = ng_search(grid, 0, 2, NG_FLOW, state);
```

The result is 6. Follow `state[i].parent` from 0 to walk toward the goal. A distance of -1 means unreachable. Invalid arguments return -2.

## Search modes

All modes use four directions and unit cost. Coordinates map to `y * width + x`. Dimensions must be positive with at most INT_MAX / 3 cells.

| Mode | Use | Parent direction |
| --- | --- | --- |
| NG_ASTAR | One path with Manhattan distance | Goal to start |
| NG_DIJKSTRA | Uniform cost baseline | Goal to start |
| NG_JUMP | Vertical-first four-way JPS variant | Goal to start, skipping horizontal runs |
| NG_FLOW | Full reverse field for many agents | Any reachable cell to goal |

Jump search skips horizontal turns that can be made earlier, stopping at forced neighbors and the goal column. Interpolate horizontal segments when walking individual cells. Read parents after a successful search. Re-run after changing walls. The caller owns scratch storage and the library does not allocate.

The playground loads the C search code as WebAssembly. Rebuild with `sh build-web.sh` using Clang and wasm-ld, then serve docs over HTTP. Tests compare all modes against an independent breadth-first search on 6,000 generated maps.


## Verification

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

[Examples](examples/) · [Contributing](CONTRIBUTING.md) · [Changes](CHANGELOG.md)
