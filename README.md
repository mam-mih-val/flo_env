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

## Slurm arrays

CMake generates both scripts in the project’s `batch/` directory from
`src/run.sh.in`. Each configure step points them at that build’s `flo`.
Both scripts use `#SBATCH --export=ALL` to inherit the exported variables
from the shell that runs `sbatch`. Activate the same ROOT environment used
for the build and export the job settings before submission. The build, project,
input lists and data must be accessible on compute nodes. Use absolute data
paths inside each list because jobs change working directory.

```bash
export FLO_LIST_DIR=/path/to/lists
sbatch --array=1-100 batch/run_fill.sh fill_run
# After preparing the combined calibration from fill results:
export FLO_CALIB_FILE=/path/to/calibration.root
sbatch --array=1-100 batch/run_correlations.sh correlations_run
```

Replace 100 with the number of lists. Task 1 reads the first non-hidden
regular file in C locale filename order. Zero-pad numeric filenames and
keep the list directory unchanged while the array runs. Set
`FLO_EFFICIENCY_FILE` to override `calib/efficiency/efficiency_pT_y.2026.12.14.root`.
The only script argument names a directory relative to the project's
`output/`. In `output/<name>/<task-id>/`, fill writes `calib.root` and
correlations writes `correlations.root`. Each stage refuses
to overwrite an existing result. Logs go to `batch/log/<stage>_<job-id>_<task-id>.log`
in the source tree. Calibration merging is a separate step.

## Run 8 calculations and plots

Run from the project directory with the combined correlations file available.
These commands recreate the named output files. Use output paths distinct
from all inputs. The v2 calculation uses the resolutions produced by R1.

```sh
build/flo macro/calculations/R1_run8.cpp correlations.root R1.root
build/flo macro/calculations/v1_run8.cpp correlations.root v1.root
build/flo macro/calculations/v2_run8.cpp correlations.root R1.root v2.root
```

For the v1 plots, supply a model file containing the truth correlations
`tru_proton_psi_rp_x1x1` and `tru_proton_psi_rp_y1y1`. Each plot accepts
two input paths, an optional output path (defaults to the macro name with
a `.png` extension), and an optional trusted ROOT style macro.

```sh
build/flo macro/draw/R1_centrality.cc R1.root correlations.root
build/flo macro/draw/v1_dd_tru_rec_pT.cc correlations.root model.root
build/flo macro/draw/v1_dd_tru_rec_y.cc correlations.root model.root
build/flo macro/draw/v1_planes_pT_y.cc v1.root model.root
```
