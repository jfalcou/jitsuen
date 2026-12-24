Changelog {#changelog}
=========

# Writing the changelog {#changelog-writing}

- Under Upcoming version, each pull request adds one entry, in the imperative, to each section its change falls under.
- An entry ends with a link to its pull request, once the pull request exists, as in
  `Add jsn::kernel::flags ([#12](https://github.com/jfalcou/jitsuen/pull/12))`.
- A version lists the sections that have entries, in this order:
  - Breaking Changes: a change that makes a project edit its code or its build. The entry gives the new form, as in
    `Rename jsn::param::value to jsn::param::initial`.
  - Features: a new entity, option, or behavior, as in `Add a kernel menu filter`. A pull request that adds an entity
    and its reference page adds no line under Documentation.
  - Fixes: a corrected defect. The entry states the correct behavior, as in
    `Keep the slider values across a change of camera`.
  - Compile Time: a change in the compilation time or memory of a project that includes the library, as in
    `Reduce the headers that jitsuen/loader.hpp includes`.
  - Documentation: a page added or rewritten, as in `Add a tutorial on writing a kernel`.
- An entry states the change alone, without the old behavior or a measure. A change to the CI, the README, or the
  tests has no entry.
- A release renames Upcoming version as `Version X.Y.Z - <name>`. `X.Y.Z` is the number set by `copa_project_version` in
  `CMakeLists.txt`, and jsn::version contains `X` and `Y`. `<name>` is the release name the maintainers choose, which
  jsn::codename contains. The next pull request opens a new Upcoming version above it.
- Remove these guidelines once the changelog has its first version section.

# Upcoming version

## Features

  * Add the kernel interface and jsn::library
  * Add the kernel demonstration application ([#3](https://github.com/jfalcou/jitsuen/pull/3))
  * Add jsn::version and jsn::codename

## Documentation

  * Add a tutorial on writing a kernel
