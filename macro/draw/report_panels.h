#pragma once
#include "ris2.h"
#include <TMultiGraph.h>
#include <TLegend.h>
#include <TCanvas.h>
#include <TLatex.h>
#include <TSystem.h>
#include <TStyle.h>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace run8 {
using std::string;
struct Curve {
  TFile* file;
  string key, label;
  double scale = 1.;
  string addKey = "";
};
using Curves = std::vector<Curve>;
const std::vector<Qn::AxisD> axes{
  {"y", std::vector<double>{0,.2,.4,.5,.6,.7,.8,.9,1}},
  {"pT", std::vector<double>{0,.2,.4,.5,.6,.8,1,1.5}},
  {"centrality",6,0,60}
};
const string xtitle[] = {"y_{cm}", "p_{T} (GeV/c)", "Centrality (%)"};
const string cuts[] = {"10-40%   /   0.4 < pT < 1.5", "10-40%   /   0.5 < y < 1", "0.5 < y < 1   /   0.4 < pT < 1.5"};
// A non-finite range in TMultiGraph can corrupt the whole PDF page.
inline void removeInvalidPoints(TGraphErrors& points) {
  for (int j=points.GetN()-1; j>=0; --j) {
    if (!std::isfinite(points.GetX()[j]) || !std::isfinite(points.GetY()[j]) ||
        !std::isfinite(points.GetErrorX(j)) || !std::isfinite(points.GetErrorY(j)))
      points.RemovePoint(j);
  }
}

struct Page {
  // The canvas is destroyed first, before the plotted objects.
  std::vector<std::unique_ptr<TMultiGraph>> graphs;
  std::vector<std::unique_ptr<TLegend>> legends;
  TCanvas canvas;
  Page(int cols,int rows) : canvas("report_page","",cols*570,rows*480) {
    canvas.Divide(cols,rows,.003,.003);
  }

  void panel(int pad, string title, int axis, const Curves& curves,
             const std::vector<Qn::AxisD>& selection = {}) {
    canvas.cd(pad);
    gPad->SetMargin(.16,.045,.14,.24);
    gPad->SetGridy();
    auto& graph = *graphs.emplace_back(std::make_unique<TMultiGraph>());
    auto& legend = *legends.emplace_back(std::make_unique<TLegend>(.09,.78,.98,.88));
    legend.SetBorderSize(0);
    legend.SetTextSize(.031);
    legend.SetNColumns(curves.size()>3 ? (curves.size()+1)/2 : curves.size());
    int colors[] = {kBlue+2,kRed+1,kTeal+3,kViolet+1,kOrange+7};
    int i=0;
    for (const auto& curve : curves) {
      int index=i++;
      if (!curve.file->Get(curve.key.c_str()) ||
          (!curve.addKey.empty() && !curve.file->Get(curve.addKey.c_str()))) {
        legend.AddEntry((TObject*)nullptr,(curve.label+" missing").c_str(),"");
        continue;
      }
      auto data = ris2::MakeDataContainer(curve.file,curve.key);
      if (!curve.addKey.empty()) data = data + ris2::MakeDataContainer(curve.file,curve.addKey);
      ris2::Result<ris2::Correlation> r(data);
      r.Rebin(selection).Project({axes[axis]}).Scale(curve.scale);
      std::unique_ptr<TGraphErrors> points(r.GetPoints());
      const int count = points->GetN();
      removeInvalidPoints(*points);
      if (!count || count != points->GetN())
        std::cerr << title << " / " << curve.key << " retained " << points->GetN()
                  << " of " << count << " points on " << axes[axis].Name() << '\n';
      if (!points->GetN()) {
        legend.AddEntry((TObject*)nullptr,(curve.label+" (no valid bins)").c_str(),"");
        continue;
      }
      points->SetMarkerColor(colors[index%5]);
      points->SetLineColor(colors[index%5]);
      points->SetMarkerStyle(20+index);
      points->SetMarkerSize(1.0);
      legend.AddEntry(points.get(),curve.label.c_str(),"p");
      graph.Add(points.release(),"P");
    }
    if (graph.GetListOfGraphs()) {
      graph.SetTitle((";"+xtitle[axis]+";").c_str());
      graph.Draw("A");
      graph.GetXaxis()->SetTitleSize(.048);
      graph.GetXaxis()->SetLabelSize(.04);
      graph.GetYaxis()->SetLabelSize(.038);
    }
    legend.Draw();
    TLatex t;
    t.SetNDC();
    t.SetTextFont(42);
    t.SetTextColor(kBlue+3);
    t.SetTextSize(.041);
    t.DrawLatex(.09,.925,title.c_str());
    if (!graph.GetListOfGraphs()) t.DrawLatex(.25,.48,"No valid data for this selection");
  }

  void row(int n, string title, const Curves& curves) {
    for (int i=0;i<3;++i) {
      std::vector<Qn::AxisD> limits;
      if (i!=0) limits.emplace_back("y",1,.5,1.);
      if (i!=1) limits.emplace_back("pT",1,.4,1.5);
      if (i!=2) limits.emplace_back("centrality",1,10.,40.);
      panel(3*n+i+1,title+"   |   "+cuts[i],i,curves,limits);
    }
  }
  void print(string name,string pdf="report.pdf") {
    canvas.Print((name+".png").c_str());
    if (gSystem->AccessPathName((name+".png").c_str())) throw std::runtime_error(name);
    canvas.Print(pdf.c_str());
  }
};

inline Curves truth(TFile& model, int n) {
  // Average 2<xx> and 2<yy> with the same bootstrap samples.
  if (n == 1) return {{&model,"tru_proton_psi_rp_x1x1","True model",1.,"tru_proton_psi_rp_y1y1"}};
  string s=std::to_string(n);
  return {{&model,"tru_proton_psi_rp_x"+s+"x"+s,"Model xx",2},
          {&model,"tru_proton_psi_rp_y"+s+"y"+s,"Model yy",2}};
}

struct ProjectionRow {
  string title;
  Curves curves;
};

inline void projections(const string& name, const std::vector<ProjectionRow>& rows,
                        const string& pdf="report.pdf") {
  const int cols = rows.size()==1 ? 2 : 4;
  for (int axis=0; axis<2; ++axis) {
    Page page(cols,4*rows.size()/cols);
    const auto& other = axes[1-axis];
    const std::vector<string> edges = axis ? std::vector<string>{"0","0.4","0.6","0.8","1.0"}
                                           : std::vector<string>{"0","0.4","0.6","1.0","1.5"};
    int pad=0;
    for (const auto& row : rows) {
      for (int i=0; i<4; ++i) {
        page.panel(++pad,row.title+"   10-40%   "+edges[i]+" < "+xtitle[1-axis]+" < "+edges[i+1],
                   axis,row.curves,{{"centrality",1,10,40},{other.Name(),1,std::stod(edges[i]),std::stod(edges[i+1])}});
      }
    }
    page.print(name+"_"+axes[axis].Name(),pdf);
  }
}
}
