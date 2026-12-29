#include "report_panels.h"

void reaction_plane(std::string input, std::string model, int n=2, std::string pdf="report.pdf") {
  using namespace run8;
  TFile data(input.c_str()), ref(model.c_str());
  string h=std::to_string(n);
  Curves curves{{&data,"pca_proton_psi_rp_x"+h+"x"+h,"PCA xx",2},
                {&data,"pca_proton_psi_rp_y"+h+"y"+h,"PCA yy",2}};
  for (auto c:truth(ref,n)) curves.push_back(c);
  projections("v"+h+"_dd_tru_rec",{{"v_{"+h+"} (RP)",curves}},pdf);
}
