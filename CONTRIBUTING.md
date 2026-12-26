# Contributing

Describe the expected result and include the smallest input that reproduces a bug. Use synthetic fixtures for private data. Keep changes focused and include a regression test.

Run these commands with C99 from the repository root. CI checks Linux, Windows and macOS.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```
