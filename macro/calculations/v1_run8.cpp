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
  // Component order follows the FHCal axis. Both pairs divide by (Rxx, Ryy).
  const std::array<std::string, 2> mixed{"y1x1", "x1y1"};
  auto* resolutions = file_out->mkdir("resolutions");
  auto* proton = file_out->mkdir("proton");
  file_out->mkdir("proton_psi");

  for (const auto& qa : ep_vectors) {
    const auto module = qa + "_mod";
    const std::vector<std::string> fullNames{"pca_proton", qa};
    const std::vector<std::string> modNames{"pca_proton", module};
    auto trueR = Correlation<2>(file, "/", std::array{qa, "psi_rp"s}, components, "_");
    auto modR = Correlation<2>(file, "/", std::array{module, "psi_rp"s}, components, "_");
    resolutions->cd();
    trueR.Save("R1." + qa + ".psi_rp");

    auto sub = Functions::VectorResolutions3S(file, "/", qa, res_vectors, components, "_");
    if (qa == "F2") {
      auto four = Functions::VectorResolutions4S(file, "/", qa, sts_vectors, ep_vectors, components, "_");
      sub.insert(sub.end(), four.begin(), four.end());
    }
    for (const auto& r : sub) r.Save("R1." + r.Title());

    proton->cd();
    for (const auto& pair : {components, mixed}) {
      // Keep u first. Reversing the vectors would interchange xy and yx.
      Correlation<2> full(file, "/", fullNames, pair, "_");
      Correlation<2> mod(file, "/", modNames, pair, "_");
      (full / trueR).Save("v1." + qa + ".psi_rp");
      (mod / modR).Save("v1." + module + ".psi_rp");
      for (const auto& r : sub) {
        (full * 2 / r).Save("v1." + r.Title());
        (mod * 2 / r).Save("v1.mod." + r.Title());
      }
    }
  }
}
