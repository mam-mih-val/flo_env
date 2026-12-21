# flo_env

Build once per setup with CMake 3.18+, Git, a C++17 compiler and ROOT
(including MathMore, Geom and ROOTDataFrame). Activate ROOT first.

```sh
source /path/to/root/bin/thisroot.sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="$ROOTSYS"
cmake --build build -j4
ctest --test-dir build --output-on-failure
```

CMake fetches FlowNICA/QnTools master and Eigen 5.0.0. For an offline
build, add both flags to the configure command, pointing to source trees.

```sh
-DFETCHCONTENT_SOURCE_DIR_QNTOOLS="$HOME/QnTools" \
-DFETCHCONTENT_SOURCE_DIR_EIGEN="$HOME/eigen-5.0.0"
```

Run trusted ROOT macros directly. The function name should match the filename.

```sh
build/flo plot.cc
build/flo vectors.cc "input file.root" output.root
build/flo 'analysis.cpp("input.root", 2)'
```

Separate arguments are strings. A quoted ROOT expression allows typed
arguments. Keep the source and build trees in place because Cling uses
their paths. Macro edits take effect on the next run.

The CMake target `flow_tools` exposes the ris2 plotting headers
(`#include "ris2.h"`), Q-vector helpers (`vector_generators.h`,
`corrections.h`, `correlation_helper.h`, `bmn_env.h`) and the shared
Calculator library. The runner loads the calc2 dictionary automatically.
Use `ris2::Correlation` for plots and `::Correlation<N>` for calc2 if
both names are in scope. BM@N simulation helpers default to the bundled
geometry. Supply experiment-specific macros, input and calibration files
separately.
