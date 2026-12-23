#include "report_panels.h"

void reaction_plane(std::string input, std::string model, int n=2, std::string pdf="report.pdf") {
  using namespace run8;
  TFile data(input.c_str()), ref(model.c_str());
  string h=std::to_string(n);
  Curves curves{{&data,"pca_proton_psi_rp_x"+h+"x"+h,"PCA xx",2},
                {&data,"pca_proton_psi_rp_y"+h+"y"+h,"PCA yy",2}};
  for (auto c:truth(ref,n)) curves.push_back(c);
  for (int axis=0;axis<2;++axis) {
    Page page(2,2);
    string other=axes[1-axis].Name();
    std::vector<string> edges=axis ? std::vector<string>{"0","0.4","0.6","0.8","1.0"}
                                  : std::vector<string>{"0","0.4","0.6","1.0","1.5"};
    for(int i=0;i<4;++i) {
      page.panel(i+1,"v_{"+h+"} (RP)    10-40%    "+edges[i]+" < "+xtitle[1-axis]+" < "+edges[i+1],
                 axis,curves,{{"centrality",1,10,40},{other,1,std::stod(edges[i]),std::stod(edges[i+1])}});
    }
    page.print("v"+h+"_dd_tru_rec_"+axes[axis].Name(),pdf);
  }
}
