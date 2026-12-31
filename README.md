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

## Run 8 report

CMake generates the executable `./process` in the project root. Run it
directly from a shell with the ROOT environment active. It uses ROOT batch
graphics, so no display or scheduler is needed.

```sh
./process correlations.root model.root
# Or choose a new output directory
./process output/run/merged.root model.root output/run/report
```

The first argument defaults to `correlations.root` in the current directory.
The model can also be supplied via `FLO_MODEL_FILE`. Without either model
setting the script looks for both truth correlations in the first file.
The current Run 8 producer needs a separate truth file for these plots.

Use a combined correlations file with the three module pairs
`F1_mod_F2_mod`, `F1_mod_F3_mod` and `F2_mod_F3_mod` for v2. Each pair
needs all eight Cartesian components of harmonics (2, 1, 1).
No ordinary F-vector triples are required.

The report compares two normalizations for the same module numerators.
The reaction-plane resolution is twice each module–psi_rp component.
The subevent calculation uses the standard F-vector resolutions
F1(F3,Tpos), F2.Tpos(F1,F3) and F3(F1,Tpos). The latter is a comparison
using standard detector resolutions, not a module-specific subevent estimate.
For example, look for `v2.F1_mod.F3_mod.psi_rp.x2x1x1` and
`v2.F1_mod.F3_mod.subevent.x2x1x1` in v2.root. In v1.root the corresponding
examples are `proton/v1.F1_mod.psi_rp.y1y1` and `proton/v1.mod.F1(F3,Tpos).y1y1`.
The standard v1 results are retained.

By default the script creates a new directory next to the input, e.g.
`correlations_report/`. It refuses to overwrite an existing directory.
It writes `R1.root`, `v1.root`, `v2.root`, one PNG per page and a combined
`report.pdf`. The 15 standard pages include the cover, proton and Q-vector
means, initial versus PCA correlations, double-differential RP comparisons,
resolutions, and v1 and v2 for each normalization. QA histograms from
`qa/` add one page per four plots. The display groups 100000-bin QA maps
into 1000 bins along that axis. The input is unchanged.

New batch jobs record the production git revision and efficiency path.
The cover also shows the git revision at report time. Rerun CMake after
updating the checkout to regenerate the scripts. If Git is inaccessible
on a worker, the scripts use the revision captured at configure time and
label it accordingly. For deployments without Git, set
`FLO_PRODUCTION_REVISION` before submitting jobs and `FLO_REPORT_REVISION`
before running `process`. An existing file without a recorded production
hash cannot establish the production revision.

Comparison panels omit points with non-finite coordinates or uncertainties.
Check the report log for the affected keys and retained point counts.
A curve marked “no valid bins” has no usable points in that selection.

For older files or
a relocated efficiency map, set `FLO_EFFICIENCY_FILE` to the original file
containing `h2_efficiency_2212_good`. Missing metadata and components
(including Tpos/Tneg means in older jobs) are labeled as unavailable.

### Combining truth files

Use a single model with both harmonics or set `FLO_V2_MODEL_FILE` for a
separate v2 reference. To combine the two JAM2 files, run

```sh
build/flo macro/calculations/combine_models.cc jam2.2026.12.03.h8.root bmn.jam2.2026.09.31.h2.v2.root jam2_model.root
./process correlations.root jam2_model.root
```

The first file supplies the primary v1 reference. The second adds v2 and
other unique containers. Its duplicate v1 keys go under `alternate_v1/`.
The model is a reference. The first argument to `process` still needs to
contain the measured module and subevent correlations.

The comparison panels show reconstructed x and y separately. Reaction-plane
components use twice the measured Cartesian product. The v1 “True model”
curve averages the two scaled components, giving ⟨xx⟩ + ⟨yy⟩. Both v1
component rows use this same reference. The four signed v2 terms in
the calculator are plotted separately against the corresponding x2 or y2
model component. The rapidity and transverse momentum projections use
10–40% centrality. The other integrated selections are 0.5–1 in rapidity
and 0.4–1.5 GeV/c in transverse momentum.

The report also shows four slices for each projection at 10–40% centrality.
The pT plots use rapidity edges 0, 0.4, 0.6, 0.8 and 1.0. The rapidity plots
use pT edges 0, 0.4, 0.6, 1.0 and 1.5 GeV/c. These selections apply to the
reaction plane, the F1, F2 and F3 v1 curves and all three v2 plane pairs.
Both resolution methods have separate `_bins_pT.png` and `_bins_y.png` pages.

The `v1_components_psi_rp` and `v1_components_subevent` pages compare all
four proton–FHCal components for each module-excluded plane. The first
index is the proton axis. The second selects the resolution. Both x1x1
and y1x1 use Rxx, while y1y1 and x1y1 use Ryy. The signed mixed components
provide a check for deviations from zero. The calculator saves all four
in `v1.root` for the full and module-excluded planes. Run `./process` again
if your correlations file already contains the mixed components.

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
