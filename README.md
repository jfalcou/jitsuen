# JITSUEN

Just In Time For The Show

## Getting it

```cmake
CPMAddPackage(NAME JITSUEN GIT_REPOSITORY https://github.com/jfalcou/jitsuen GIT_TAG main)
target_link_libraries(mine PRIVATE jitsuen::jitsuen)
```

Or point CMake at an installed copy:

```cmake
find_package(jitsuen REQUIRED)
target_link_libraries(mine PRIVATE jitsuen::jitsuen)
```

## Building it

```bash
cmake -S . -B build -G Ninja
cmake --build build --target jitsuen-test
ctest --test-dir build
```

`JITSUEN_BUILD_DOCUMENTATION=ON` adds the `jitsuen-doxygen` target, `JITSUEN_ENABLE_SANITIZERS=ON`
builds the tests under ASan and UBSan, and `JITSUEN_ENABLE_COVERAGE=ON` adds `jitsuen-coverage-report`.
