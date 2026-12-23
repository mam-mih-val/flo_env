#include "functions.h"
#include <memory>
#include <stdexcept>
//
// Created by mikhail on 8/1/21.
//

void R1_run8(std::string input = "correlations.root", std::string output = "R1.root") {
  std::unique_ptr<TFile> file_ptr(TFile::Open(input.c_str()));
  auto* file = file_ptr.get();
  if (!file || file->IsZombie()) throw std::runtime_error("Cannot open " + input);
  std::unique_ptr<TFile> file_out_ptr(TFile::Open(output.c_str(), "RECREATE"));
  auto* file_out = file_out_ptr.get();
  if (!file_out || file_out->IsZombie()) throw std::runtime_error("Cannot open " + output);
  std::vector<std::string> ep_vectors{ "F1", "F2", "F3" };
  std::vector<std::string> res_vectors{ "F1", "F2", "F3", "Tneg", "Tpos"};
  std::vector<std::string> sts_vectors{ "Tneg", "Tpos" };
  std::array<std::string, 2> components{"x1x1", "y1y1"};

  file_out->cd();
  file_out->mkdir("resolutions");
  file_out->mkdir("proton");

  for( auto qa : ep_vectors ){
    // Each Cartesian reaction-plane component carries half the resolution.
    auto module = qa + "_mod";
    auto rp = Correlation<2>(file, "/", std::array{module, std::string("psi_rp")}, components, "_");
    file_out->cd("resolutions");
    (rp * 2).Save("R1." + module + ".psi_rp");

    auto res_v = Functions::VectorResolutions3S( file, "/", qa, res_vectors, components, "_" );
    for( auto R1 : res_v ) {
      file_out->cd("resolutions");
      R1.Save("R1."+R1.Title());
    }
  }

  {
    std::string qa = "F2";
    auto res_v = Functions::VectorResolutions4S(file, "/", qa, sts_vectors, ep_vectors, components, "_");

    for (auto R1 : res_v) {
      file_out->cd("resolutions");
      R1.Save("R1." + R1.Title());
    }
  }

  file_out->Close();
  file->Close();
}
