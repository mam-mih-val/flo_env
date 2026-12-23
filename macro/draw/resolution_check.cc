#include "report_panels.h"

void resolution_check(std::string input) {
  using namespace run8;
  TFile data(input.c_str()), res("R1.root");
  Page page(3,2);
  for (int i=0;i<3;++i) {
    string f="F"+std::to_string(i+1);
    string other=i==0 ? "F3" : "F1";
    string method=i==1 ? "F2.Tpos(F1,F3)" : f+"("+other+",Tpos)";
    string minus=i==1 ? "F2.Tneg(F1,F3)" : f+"("+other+",Tneg)";
    string three=f+(i==0 ? "(F2,F3)" : i==1 ? "(F1,F3)" : "(F1,F2)");
    for (int j=0;j<2;++j) {
      string xy=j ? "y1y1" : "x1x1";
      Curves curves{{&res,"resolutions/R1."+method+"."+xy,method},
                    {&res,"resolutions/R1."+minus+"."+xy,minus},
                    {&res,"resolutions/R1."+three+"."+xy,three},
                    {&data,f+"_psi_rp_"+xy,"True F",2},
                    {&data,f+"_mod_psi_rp_"+xy,"True module",2}};
      page.panel(3*j+i+1,"R_{1}   /   "+f+"   /   "+xy,2,curves);
    }
  }
  page.print("R1_centrality");
}
