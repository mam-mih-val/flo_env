#include "report_panels.h"

// The calculator stores the signed tensor factors in the v2 components.
void flow_comparison(std::string model, std::string model2, bool subevent) {
  using namespace run8;
  TFile v1("v1.root"), v2("v2.root"), truth1(model.c_str()), truth2(model2.c_str());
  string method = subevent ? "subevent" : "psi_rp";
  string tag = subevent ? "reco R_{1}" : "true R_{1}";
  const string planes[] = {"F1","F2","F3"};
  const string resolutions[] = {"F1(F3,Tpos)","F2.Tpos(F1,F3)","F3(F1,Tpos)"};
  auto compare = [](const string& name, const std::vector<ProjectionRow>& rows) {
    {
      Page page(3,rows.size());
      for (size_t i=0;i<rows.size();++i) page.row(i,rows[i].title,rows[i].curves);
      page.print(name);
    }
    projections(name+"_bins",rows);
  };
  {
    std::vector<ProjectionRow> rows;
    for (int i=0;i<2;++i) {
      string component = i ? "y1y1" : "x1x1";
      Curves curves;
      for (int j=0;j<3;++j) {
        string key = subevent ? "mod."+resolutions[j] : planes[j]+"_mod.psi_rp";
        curves.push_back({&v1,"proton/v1."+key+"."+component,planes[j]+" mod"});
      }
      curves.push_back(truth(truth1,1).front());
      rows.push_back({"v_{1} "+component+"  "+tag,curves});
    }
    compare(subevent ? "v1_planes_subevent" : "v1_planes_pT_y",rows);
  }
  {
    std::vector<ProjectionRow> rows;
    for (int j=0;j<3;++j) {
      string key = subevent ? "mod."+resolutions[j] : planes[j]+"_mod.psi_rp";
      Curves curves;
      for (string component : {"x1x1","y1x1","y1y1","x1y1"})
        curves.push_back({&v1,"proton/v1."+key+"."+component,component});
      rows.push_back({"v_{1} "+planes[j]+" mod  "+tag,curves});
    }
    compare("v1_components_"+method,rows);
  }
  const string components[] = {"x2x1x1","x2y1y1","y2x1y1","y2y1x1"};
  for (int k=0;k<2;++k) {
    std::vector<ProjectionRow> rows;
    for (int i=0;i<2;++i) {
      string component=components[2*k+i];
      Curves curves;
      for (int a=0;a<3;++a) for (int b=a+1;b<3;++b) {
        string key="v2."+planes[a]+"_mod."+planes[b]+"_mod."+method+"."+component;
        curves.push_back({&v2,key,planes[a]+"#times"+planes[b]+" mod"});
      }
      curves.push_back(truth(truth2,2)[k]);
      rows.push_back({"v_{2} "+component+"  "+tag,curves});
    }
    compare("v2_"+method+(k ? "_y" : "_x"),rows);
  }
}
