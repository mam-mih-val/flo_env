#include "functions.h"
#include <memory>
#include <stdexcept>
//
// Created by mikhail on 8/1/21.
//

void v2_run8(std::string input = "correlations.root", std::string resolution = "R1.root", std::string output = "v2.root") {
  std::unique_ptr<TFile> file_ptr(TFile::Open(input.c_str()));
  auto* file = file_ptr.get();
  if (!file || file->IsZombie()) throw std::runtime_error("Cannot open " + input);
  std::unique_ptr<TFile> file_res_ptr(TFile::Open(resolution.c_str()));
  auto* file_res = file_res_ptr.get();
  if (!file_res || file_res->IsZombie()) throw std::runtime_error("Cannot open " + resolution);
  std::unique_ptr<TFile> file_out_ptr(TFile::Open(output.c_str(), "RECREATE"));
  auto* file_out = file_out_ptr.get();
  if (!file_out || file_out->IsZombie()) throw std::runtime_error("Cannot open " + output);
  file_out->cd();

  std::vector< std::vector<std::string> > qa_qb_vectors{
    std::vector<std::string>{ "F1", "F3" },
    std::vector<std::string>{ "F1", "F2" },
    std::vector<std::string>{ "F2", "F3" },
  };

  std::vector< std::vector<std::string> > res_vectors{
    std::vector<std::string>{ "R1.F1(F3,Tpos)", "R1.F3(F1,Tpos)" },
    std::vector<std::string>{ "R1.F1(F3,Tpos)", "R1.F2.Tpos(F1,F3)" },
    std::vector<std::string>{ "R1.F2.Tpos(F1,F3)", "R1.F3(F1,Tpos)" },
  };

  auto particle = std::string{"pca_proton"};
  auto tensor = std::array<double, 8>{
    4, -4, 4, 4,
    4, 4, 4, 4,
  };

  auto i=size_t{0};
  for( const auto& names_qa_qb : qa_qb_vectors ){
    auto name_qa = names_qa_qb.at(0);
    auto name_qb = names_qa_qb.at(1);

    auto res_a_name = res_vectors[i][0];
    auto res_b_name = res_vectors[i][1];
    ++i;

    auto proton_qa_qb = Correlation<8>( file, "/", std::vector{particle, name_qa + "_mod", name_qb + "_mod"},
      std::array<std::string, 8>{
        "x2x1x1",
        "x2y1y1",
        "y2x1y1",
        "y2y1x1",

        "x2x1y1",
        "x2y1x1",
        "y2x1x1",
        "y2y1y1",
      }, "_" );

    auto save_v2 = [&](const std::string& first, const std::string& second, const std::string& method) {
      auto R1_a = Correlation<8>( file_res, "/resolutions", std::vector{first},
        std::array<std::string, 8>{
          "x1x1", "y1y1", "x1x1", "y1y1",
          "x1x1", "y1y1", "x1x1", "y1y1",
        }, "." );
      auto R1_b = Correlation<8>( file_res, "/resolutions", std::vector{second},
        std::array<std::string, 8>{
          "x1x1", "y1y1", "y1y1", "x1x1",
          "y1y1", "x1x1", "x1x1", "y1y1",
        }, "." );

      auto v2 = ( proton_qa_qb * tensor ) / ( R1_a * R1_b );

      file_out->cd();

      v2.Save("v2." + name_qa + "_mod." + name_qb + "_mod." + method);
    };
    save_v2(res_a_name, res_b_name, "subevent");
    save_v2("R1." + name_qa + "_mod.psi_rp", "R1." + name_qb + "_mod.psi_rp", "psi_rp");
  }

  file_out->Close();
  file->Close();
}
