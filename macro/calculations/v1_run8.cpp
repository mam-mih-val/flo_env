#include "functions.h"
#include <memory>
#include <stdexcept>
//
// Created by mikhail on 8/1/21.
//
#include <array>
void v1_run8(std::string input = "correlations.root", std::string output = "v1.root") {
  using namespace std::string_literals;
  std::unique_ptr<TFile> file_ptr(TFile::Open(input.c_str()));
  auto* file = file_ptr.get();
  if (!file || file->IsZombie()) throw std::runtime_error("Cannot open " + input);
  std::unique_ptr<TFile> file_out_ptr(TFile::Open(output.c_str(), "RECREATE"));
  auto* file_out = file_out_ptr.get();
  if (!file_out || file_out->IsZombie()) throw std::runtime_error("Cannot open " + output);
  std::vector<std::string> ep_vectors{ "F1", "F2", "F3" };
  std::vector<std::string> res_vectors{ "F1", "F2", "F3", "Tneg", "Tpos"};
  std::vector<std::string> sts_vectors{ "Tneg", "Tpos"};
  std::array<std::string, 2> components{"x1x1", "y1y1"};
  std::array<std::string, 2> components_psi{"x1x1x2", "y1y1x2"};

  file_out->cd();
  file_out->mkdir("resolutions");
  file_out->mkdir("proton");
  file_out->mkdir("proton_psi");

  for( auto qa : ep_vectors ){
    Correlation<2> proton_qa( file, "/", std::array{"pca_proton"s, qa}, components, "_");
    // Correlation<2> proton_qa_psi( file, "/", std::vector{"pca_proton"s, qa, "psi_rp"s}, components_psi, "_");
    auto tru_R1 = Correlation<2>{ file, "/", std::array{qa, "psi_rp"s}, components, "_" };
    auto v1_tru_R = proton_qa / tru_R1;
    const auto module = qa + "_mod";
    Correlation<2> proton_mod(file, "/", std::array{"pca_proton"s, module}, components, "_");
    Correlation<2> mod_rp(file, "/", std::array{module, "psi_rp"s}, components, "_");
    file_out->cd("proton");
    (proton_mod / mod_rp).Save("v1." + module + ".psi_rp");
    // auto v1_psi_tru_R = proton_qa_psi * std::array{2., -2.} / tru_R1;
    file_out->cd("resolutions");
    tru_R1.Save( "R1."+qa+".psi_rp" );
    file_out->cd("proton");
    v1_tru_R.Save( "v1."+qa+".psi_rp" );
    file_out->cd("proton_psi");
    // v1_psi_tru_R.Save( "v1."+qa+".psi_rp" );
    auto res_v = Functions::VectorResolutions3S( file, "/", qa, res_vectors, components, "_" );
    for( auto R1 : res_v ) {
      auto v1_proton = proton_qa * 2 / R1;
      // auto v1_proton_psi = proton_qa_psi * std::array{4., -4.} / R1;
      file_out->cd("resolutions");
      R1.Save("R1."+R1.Title());

      file_out->cd("proton");
      v1_proton.Save("v1."+R1.Title());
      (proton_mod * 2 / R1).Save("v1.mod." + R1.Title());
      file_out->cd("proton_psi");
      // v1_proton_psi.Save("v1."+R1.Title());
    }
  }

//  *******************************************
//  Calculation of flow for F2 with 4-sub method
//  *******************************************

  {
    std::string qa = "F2";
    auto res_v = Functions::VectorResolutions4S(file, "/", qa, sts_vectors, ep_vectors, components, "_");
    Correlation<2> proton_qa( file, "/", std::array{"pca_proton"s, qa}, components, "_");
    // Correlation<2> proton_qa_psi( file, "/", std::vector{"pca_proton"s, qa, "psi_rp"s}, components_psi, "_");

    Correlation<2> proton_mod(file, "/", std::array{"pca_proton"s, qa + "_mod"}, components, "_");
    for (auto R1 : res_v) {
      auto v1_proton = proton_qa * 2 / R1;
      // auto v1_proton_psi = proton_qa_psi * std::array{4., -4.} / R1;

      file_out->cd("resolutions");
      R1.Save("R1." + R1.Title());

      file_out->cd("proton");
      v1_proton.Save("v1."+R1.Title());
      (proton_mod * 2 / R1).Save("v1.mod." + R1.Title());
      file_out->cd("proton_psi");
      // v1_proton_psi.Save("v1."+R1.Title());
    }
  }

  file_out->Close();
  file->Close();
}
