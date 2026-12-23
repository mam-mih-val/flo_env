#include "ris2.h"
// #include "src/wrap.h"
// #include "src/wrap.h"
#include <Axis.hpp>
#include <Rtypes.h>
#include <TAttMarker.h>
#include <TGraphErrors.h>
#include <TLegend.h>
#include <string>

void v1_planes_pT_y(std::string file_in, std::string file_model,
    std::string output = "v1_planes_pT_y.png", std::string style = "", std::string pdf = "", bool subevent = false) {
  using namespace ris2;

  if (!style.empty()) gROOT->Macro(style.c_str());


  auto bunch = Bunch<ris2::Correlation>{};
  bunch
  // x2x1x1
    .AddToBunch(
      "#LTF1#timesF3#GT",
      file_in,
      std::vector<std::string>{
        // "proton/v1.F1s(F3s,Tpos).y1y1",
        subevent ? "proton/v1.mod.F1(F3,Tpos).y1y1" : "proton/v1.F1_mod.psi_rp.y1y1",
    })
    .AddToBunch(
      "#LTF1#timesF3#GT",
      file_in,
      std::vector<std::string>{
        // "proton/v1.F2.Tpos(F1,F3).y1y1",
        subevent ? "proton/v1.mod.F2.Tpos(F1,F3).y1y1" : "proton/v1.F2_mod.psi_rp.y1y1",
    })
    .AddToBunch(
      "#LTF2#timesF3#GT",
      file_in,
      std::vector<std::string>{
        // "proton/v1.F3(F1,Tpos).y1y1",
        subevent ? "proton/v1.mod.F3(F1,Tpos).y1y1" : "proton/v1.F3_mod.psi_rp.y1y1",
    })
  ;
  bunch.GetPalette().SetPalette( std::vector{
      Style().SetColor( kRed ).SetMarker(kFullCircle),
      Style().SetColor( kBlue ).SetMarker(kFullCircle),
      Style().SetColor( kGreen+2 ).SetMarker(kFullCircle),

      Style().SetColor( kRed ).SetMarker(kOpenCircle),
      Style().SetColor( kBlue ).SetMarker(kOpenCircle),
      Style().SetColor( kGreen+2 ).SetMarker(kOpenCircle),

      Style().SetColor( kRed ).SetMarker(kOpenSquare),
      Style().SetColor( kBlue ).SetMarker(kOpenSquare),
      Style().SetColor( kGreen+2 ).SetMarker(kOpenSquare),
  } );

  auto y_proj = bunch;
  y_proj.Perform( []( auto& w ){
    w
      .Rebin( std::vector<Qn::AxisD>{
        {"centrality", 1, 10, 40},
        {"pT", 1, 0.4, 1.5 },
      } )
      .Project( std::vector<Qn::AxisD>{{ "y", std::vector<double>{ 0, 0.2, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1 } }} );
  } );


  auto pT_proj = bunch;
  pT_proj.Perform( []( auto& w ){
    w
      .Rebin( std::vector<Qn::AxisD>{
        {"centrality", 1, 10, 40},
        {"y", 1, 0.5, 1.0 }
      } )
      .Project( std::vector<Qn::AxisD>{{"pT", std::vector<double>{ 0, 0.2, 0.4, 0.5, 0.6, 0.8, 1.0, 1.5 } }} );
  } );

  auto c_proj = bunch;
  c_proj.Perform( []( auto& w ){
    w
      .Rebin( std::vector<Qn::AxisD>{
        {"pT", 1, 0.5, 1.5},
        {"y", 1, 0.5, 1.0 }
      } )
      .Project( std::vector<Qn::AxisD>{ {"centrality", 6, 0, 60} } );
  } );

  auto bunch_model = Bunch<ris2::Correlation>{};
  bunch_model
  // x2x1x1
    .AddToBunch(
      "#LTF1#timesF3#GT",
      file_model,
      std::vector<std::string>{
        "tru_proton_psi_rp_x1x1",
        "tru_proton_psi_rp_y1y1",
      },
      std::vector<double>{2.0, 2.0}
    )
    // .AddToBunch(
    //   "v_{1}{#psi}",
    //   file_in,
    //   std::vector<std::string>{
    //     "proton_psi/v1.F1.psi_rp.y1y1x2",
    //   }, std::vector<double>{1.0}
    // )
    // .AddToBunch(
    //   "v_{1}{#psi}",
    //   file_in,
    //   std::vector<std::string>{
    //     // "proton_psi/v1.F2.Tpos(F1,F3).y1y1x2",
    //     "proton_psi/v1.F2.psi_rp.y1y1x2",
    //   }, std::vector<double>{1.0}
    // )
    // .AddToBunch(
    //   "v_{1}{#psi}",
    //   file_in,
    //   std::vector<std::string>{
    //     // "proton_psi/v1.F3(F1,Tpos).y1y1x2",
    //     "proton_psi/v1.F3.psi_rp.y1y1x2",
    //   }, std::vector<double>{1.0}
    // )
  ;
  bunch_model.GetPalette().SetPalette( std::vector{
      Style().SetColor( kBlack ).SetMarker(-1),
      Style().SetColor( kRed ).SetMarker(-1),
      Style().SetColor( kBlue+2 ).SetMarker(-1),
      Style().SetColor( kGreen+2 ).SetMarker(-1),
  } );

  auto y_model = bunch_model;
  y_model.Perform( []( auto& w ){
    w
      .Rebin( std::vector<Qn::AxisD>{
        {"centrality", 1, 10, 40},
        {"pT", 1, 0.4, 1.5 },
      } )
      .Project( std::vector<Qn::AxisD>{{"y", std::vector<double>{ 0, 0.2, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1 } }} );
      // .Project( std::vector<Qn::AxisD>{{"y", 5, 0.0, 1.0 }} );
  } );


  auto pT_model = bunch_model;
  pT_model.Perform( []( auto& w ){
    w
      .Rebin( std::vector<Qn::AxisD>{
        {"centrality", 1, 10, 40},
        { "y", 1, 0.5, 1.0 }
      } )
      .Project( std::vector<Qn::AxisD>{{"pT", std::vector<double>{ 0, 0.2, 0.4, 0.5, 0.6, 0.8, 1.0, 1.5 } }} );
      // .Project( std::vector<Qn::AxisD>{{"pT", 4, 0.0, 1.6 }} );
  } );

  auto c_model = bunch_model;
  c_model.Perform( []( auto& w ){
    w
      .Rebin( std::vector<Qn::AxisD>{
        {"pT", 1, 0.5, 1.5},
        {"y", 1, 0.5, 1.0 }
      } )
      .Project( std::vector<Qn::AxisD>{ {"centrality", 6, 0, 60} } );
  } );

  auto leg1 = new TLegend( 0.2, 0.55, 0.85, 0.80 );
  (*y_proj);
  leg1->AddEntry(y_proj[0].GetResult()->Clone(), subevent ? "F1 mod (subevent)" : "F1 mod (RP)", "P");
  leg1->AddEntry(y_proj[1].GetResult()->Clone(), subevent ? "F2 mod (subevent)" : "F2 mod (RP)", "P");
  leg1->AddEntry(y_proj[2].GetResult()->Clone(), subevent ? "F3 mod (subevent)" : "F3 mod (RP)", "P");

  auto plot = Plot( {3000, 1100} );

  auto zero_line_y = new TLine( 0.0, 0.0, 1.0, 0.0 );
  zero_line_y->SetLineStyle(9);

  auto zero_line_pT = new TLine( 0.0, 0.0, 1.5, 0.0 );
  zero_line_pT->SetLineStyle(9);

  auto zero_line_c = new TLine( 0.0, 0.0, 60.0, 0.0 );
  zero_line_c->SetLineStyle(9);

  plot.AddSubPlot( std::vector<double>{ 0.0, 0.0, 0.33, 1.0 } )
      .SetXAxis(Axis().SetTitle("y_{cm}").SetLo(-0.0).SetHi(1.))
      .SetYAxis(Axis().SetTitle("v_{1}").SetLo(-0.1).SetHi(0.35))
      .AddText( Text().SetText("JAM Xe+Cs 3.8A GeV").SetPosition({0.25, 0.9}).SetSize(0.04) )
      .AddText( Text().SetText("10-40%; 0.4<p_{T}<1.5 (GeV/c)").SetPosition({0.25, 0.85}).SetSize(0.035) )
      .AddToPlot( *y_proj )
      .AddToPlot( *y_model )
      .AddLine( zero_line_y )
      // .AddLegend( leg2 )
      ;

  plot.AddSubPlot( std::vector<double>{ 0.33, 0.0, 0.66, 1.0 } )
      .SetXAxis(Axis().SetTitle("p_{T} (GeV/c)").SetLo(0.0).SetHi(1.5))
      .SetYAxis(Axis().SetTitle("v_{1}").SetLo(-0.1).SetHi(0.35))
      .AddText( Text().SetText("JAM Xe+Cs 3.8A GeV").SetPosition({0.25, 0.9}).SetSize(0.04) )
      .AddText( Text().SetText("10-40%; 0.5<y_{cm}<1.0").SetPosition({0.25, 0.85}).SetSize(0.035) )
      .AddToPlot( *pT_proj )
      .AddToPlot( *pT_model )
      .AddLine( zero_line_pT )
      .AddLegend( leg1 )
      ;

  plot.AddSubPlot( std::vector<double>{ 0.66, 0.0, 0.99, 1.0 } )
      .SetXAxis(Axis().SetTitle("centrality (%)").SetLo(0.0).SetHi(60.0))
      .SetYAxis(Axis().SetTitle("v_{1}").SetLo(-0.1).SetHi(0.35))
      .AddText( Text().SetText("JAM Xe+Cs 3.8A GeV").SetPosition({0.25, 0.9}).SetSize(0.04) )
      .AddText( Text().SetText("0.4<p_{T}<1.5 (GeV/c); 0.5<y_{cm}<1.0").SetPosition({0.25, 0.85}).SetSize(0.035) )
      .AddToPlot( *c_proj )
      .AddToPlot( *c_model )
      .AddLine( zero_line_c )
      ;

  plot.Print(output, pdf);
}
