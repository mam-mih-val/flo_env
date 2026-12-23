#include "report_panels.h"

void vector_qa(std::string input) {
  using namespace run8;
  TFile data(input.c_str());
  {
    Page p(3,2);
    for (int i=0;i<2;++i) {
      string v=i ? "pca_proton" : "ini_proton";
      Curves means;
      for (string s:{"x1","y1","x2","y2"}) means.push_back({&data,v+"_"+s,s});
      p.row(i,i ? "PCA proton" : "Initial proton",means);
    }
    p.print("proton_means");
  }
  {
    Page p(3,2);
    int i=0;
    for (string v:{"F1","F2","F3","Tpos","Tneg"}) {
      p.panel(++i,v+"   |   Mean Q components",2,
              {{&data,v+"_x1","x1"},{&data,v+"_y1","y1"}});
    }
    p.print("q_means");
  }
  Page p(3,1);
  Curves products;
  for (string s:{"x1x1","y1y1","x1y1","y1x1"})
    products.push_back({&data,"pca_proton_ini_proton_"+s,s});
  p.row(0,"PCA #times initial",products);
  p.print("proton_correlations");
}
