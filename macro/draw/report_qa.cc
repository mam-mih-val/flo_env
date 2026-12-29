#include <TCanvas.h>
#include <TFile.h>
#include <TKey.h>
#include <TH2.h>
#include <TText.h>
#include <TStyle.h>
#include <TSystem.h>
#include <memory>
#include <string>
#include <vector>

namespace run8 {
void label(double x, double y, const std::string& value, double size = .035, int color = 1) {
  TText t;
  t.SetNDC();
  t.SetTextFont(42);
  t.SetTextColor(color);
  t.SetTextSize(size);
  t.DrawText(x,y,value.c_str());
}

void save(TCanvas& c, const std::string& name, const char* pdf = "report.pdf") {
  auto png = name + ".png";
  c.Print(png.c_str());
  if (gSystem->AccessPathName(png.c_str())) throw std::runtime_error("Failed to write " + png);
  c.Print(pdf);
}

void histogram(TH1& h) {
  const std::string name = h.GetName();
  gPad->SetLogz(name == "h2_modE_modId");
  gPad->SetRightMargin(h.GetDimension()==2 ? .16 : .06);
  gPad->SetLeftMargin(.14);
  gPad->SetBottomMargin(.14);
  h.SetStats(false);
  h.SetLineColor(kBlue+2);
  h.SetLineWidth(2);
  auto drawn = h.DrawCopy(h.GetDimension()==2 ? "COLZ" : "HIST");
  // Group only the plotted copy, keeping the original 200 x 200 map intact.
  if (name == "h2_fhcal_x_y_f1" || name == "h2_fhcal_x_y_f2" || name == "h2_fhcal_x_y_f3") {
    auto map = dynamic_cast<TH2*>(drawn);
    if (map && map->GetNbinsX()==200 && map->GetNbinsY()==200) map->Rebin2D(5,5);
  }
}
}

void report_qa(std::string input, std::string efficiency, std::string revision,
               std::string model, std::string model2) {
  using namespace run8;
  TFile data(input.c_str());
  auto source = data.Get<TNamed>("efficiency_file");
  auto recorded = source ? std::string(source->GetTitle()) : "";
  if (efficiency.empty()) efficiency = recorded;
  TCanvas cover("overview", "", 1600, 900);
  cover.Divide(2,1);
  cover.cd(1);
  label(.06,.88,"BM@N   /   Run 8 proton flow",.054,kBlue+3);
  double y = .76;
  auto field = [&](std::string heading, std::string value) {
    label(.06,y,heading,.028,kTeal+3);
    label(.06,y-.055,value,std::min(.036,1.42/std::max(1.,double(value.size()))));
    y -= .113;
  };
  field("Correlations",gSystem->BaseName(input.c_str()));
  auto production = data.Get<TNamed>("production_revision");
  field("Production git revision",production ? production->GetTitle() : "Not recorded");
  field("Report git revision",revision);
  field("Efficiency used in production",recorded.empty() ? "Not recorded" : gSystem->BaseName(recorded.c_str()));
  field("Efficiency displayed",efficiency.empty() ? "Not supplied" : gSystem->BaseName(efficiency.c_str()));
  field("Model  /  v1",gSystem->BaseName(model.c_str()));
  field("Model  /  v2",gSystem->BaseName(model2.c_str()));
  cover.cd(2);
  std::unique_ptr<TFile> eff;
  if (!efficiency.empty()) eff.reset(TFile::Open(efficiency.c_str()));
  auto map = eff && !eff->IsZombie() ? eff->Get<TH2>("h2_efficiency_2212_good") : nullptr;
  if (map) histogram(*map);
  else {
    label(.08,.53,"Efficiency map unavailable",.042);
    label(.08,.46,"Set FLO_EFFICIENCY_FILE to the production file.");
  }
  save(cover,"overview","report.pdf(");

  auto qa = data.GetDirectory("qa");
  std::vector<std::string> names;
  if (qa) {
    TIter next(qa->GetListOfKeys());
    while (auto key = static_cast<TKey*>(next())) {
      auto cls = TClass::GetClass(key->GetClassName());
      if (cls && cls->InheritsFrom(TH1::Class())) names.emplace_back(key->GetName());
    }
  }
  if (names.empty()) std::cerr << "No QA histograms in input/qa\n";
  for (size_t i=0; i<names.size(); i+=4) {
    TCanvas page("qa_page","",1600,1050);
    page.Divide(2,2);
    for (size_t j=i; j<std::min(i+4,names.size()); ++j) {
      page.cd(j-i+1);
      std::unique_ptr<TH1> h(qa->Get<TH1>(names[j].c_str()));
      if (!h) throw std::runtime_error("Cannot read QA histogram " + names[j]);
      h->SetDirectory(nullptr);
      h->SetTitle(names[j].c_str());
      // Limit the drawing cost of the 100000-bin QA maps.
      if (auto two = dynamic_cast<TH2*>(h.get())) {
        if (two->GetNbinsY()==100000) two->RebinY(100);
      }
      histogram(*h);
    }
    save(page,"qa_"+std::to_string(i/4+1));
  }
}
