#include "calculations/R1_run8.cpp"
#include "calculations/v1_run8.cpp"
#include "calculations/v2_run8.cpp"
#include "draw/R1_centrality.cc"
#include "draw/v1_dd_tru_rec_pT.cc"
#include "draw/v1_dd_tru_rec_y.cc"
#include "draw/v1_planes_pT_y.cc"

void report(std::string input, std::string model) {
  gROOT->SetBatch(true);
  try {
    {
      TFile truth(model.c_str());
      if (!truth.GetKey("tru_proton_psi_rp_x1x1") || !truth.GetKey("tru_proton_psi_rp_y1y1"))
        throw std::runtime_error("Missing truth correlations. Pass a model ROOT file as the second argument.");
      TFile data(input.c_str());
      for (auto pair : {"F1_mod_F2_mod", "F1_mod_F3_mod", "F2_mod_F3_mod"}) {
        for (auto u : {"x2", "y2"}) for (auto a : {"x1", "y1"}) for (auto b : {"x1", "y1"}) {
          auto key = std::string("pca_proton_") + pair + "_" + u + a + b;
          if (!data.GetKey(key.c_str()))
            throw std::runtime_error("Missing module correlation " + key);
        }
      }
    }
    R1_run8(input);
    v1_run8(input);
    v2_run8(input);
    // ROOT opens the multipage file on '(' and closes it on ')'.
    R1_centrality("R1.root", input, "R1_centrality.png", "", "report.pdf(");
    v1_dd_tru_rec_pT(input, model, "v1_dd_tru_rec_pT.png", "", "report.pdf");
    v1_dd_tru_rec_y(input, model, "v1_dd_tru_rec_y.png", "", "report.pdf");
    v1_planes_pT_y("v1.root", model, "v1_planes_pT_y.png", "", "report.pdf");
    v1_planes_pT_y("v1.root", model, "v1_planes_subevent.png", "", "report.pdf)", true);
  } catch (const std::exception& e) {
    std::cerr << "Report failed: " << e.what() << std::endl;
    gSystem->Exit(1);
  }
}
