#include "ris2.h"
#include <TKey.h>
#include <TNamed.h>
#include <TSystem.h>

// Keep duplicate measurements separate. Adding them would mix model samples.
void combine_models(std::string v1, std::string v2, std::string output) {
  TFile first(v1.c_str()), second(v2.c_str());
  if (first.IsZombie() || second.IsZombie()) throw std::runtime_error("Cannot open model inputs");
  for (auto key : {"tru_proton_psi_rp_x1x1","tru_proton_psi_rp_y1y1"})
    if (!first.GetKey(key)) throw std::runtime_error(key);
  for (auto key : {"tru_proton_psi_rp_x2x2","tru_proton_psi_rp_y2y2"})
    if (!second.GetKey(key)) throw std::runtime_error(key);
  TFile out(output.c_str(),"CREATE");
  if (out.IsZombie()) throw std::runtime_error("Choose a new output path");
  auto extra = out.mkdir("alternate_v1");
  for (auto source : {&first, &second}) {
    TIter next(source->GetListOfKeys());
    while (auto key = static_cast<TKey*>(next())) {
      std::string name = key->GetName();
      if (std::string(key->GetClassName()).find("Qn::DataContainer") != 0) continue;
      auto dest = source == &second && first.GetKey(name.c_str()) ? extra : &out;
      std::unique_ptr<TObject> value(key->ReadObj());
      if (!value || dest->WriteTObject(value.get(),name.c_str()) <= 0)
        throw std::runtime_error("Cannot copy " + name);
    }
  }
  out.cd();
  TNamed("model_v1_source",gSystem->BaseName(v1.c_str())).Write();
  TNamed("model_v2_source",gSystem->BaseName(v2.c_str())).Write();
  out.Close();
}
