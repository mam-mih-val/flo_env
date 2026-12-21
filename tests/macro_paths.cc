#include <TSystem.h>
#include <string>

void macro_paths(std::string list, std::string efficiency, std::string geometry) {
  if (list != "/scratch1/example/flo_env/batch/bmn_jam2_md2/093.list" ||
      efficiency != "/scratch1/example/flo_env/calib/efficiency/efficiency_pT_y.2026.12.14.root" ||
      geometry != "/scratch1/example/flo_env/calib/geometry/full_geometry.root")
    gSystem->Exit(1);
}
