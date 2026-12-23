#include "calculations/R1_run8.cpp"
#include "calculations/v1_run8.cpp"
#include "calculations/v2_run8.cpp"
#include "draw/report_qa.cc"
#include "draw/vector_qa.cc"
#include "draw/reaction_plane.cc"
#include "draw/resolution_check.cc"
#include "draw/flow_comparison.cc"

void report(std::string input, std::string model, std::string model2 = "",
            std::string efficiency = "", std::string revision = "unavailable") {
  if (model2.empty()) model2 = model;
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
    report_qa(input,efficiency,revision,model,model2);
    vector_qa(input);
    reaction_plane(input,model,1);
    reaction_plane(input,model2,2);
    resolution_check(input);
    flow_comparison(model,model2,false);
    flow_comparison(model,model2,true);
    TCanvas close_pdf("close_pdf","",800,600);
    close_pdf.Print("report.pdf]");
  } catch (const std::exception& e) {
    std::cerr << "Report failed: " << e.what() << std::endl;
    gSystem->Exit(1);
  }
}
