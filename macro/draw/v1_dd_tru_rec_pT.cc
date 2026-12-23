#include "ris2.h"
// #include "src/wrap.h"
// #include "src/wrap.h"
#include <Axis.hpp>
#include <Rtypes.h>
#include <TAttMarker.h>
#include <TGraphErrors.h>
#include <TLegend.h>
#include <string>

void v1_dd_tru_rec_pT(std::string file_in, std::string file_model,
    std::string output = "v1_dd_tru_rec_pT.png", std::string style = "", std::string pdf = "") {
  using namespace ris2;

  if (!style.empty()) gROOT->Macro(style.c_str());


  auto correlation_name = std::string{ "pca_proton_psi_rp" };

  auto bunch_data_xx = DoubleDifferential{"v_{1}{F1}",
    file_in,
    std::vector<std::string>{
        std::string{correlation_name}.append("_x1x1"),
    },
    std::vector<double>{2.0}
  };

  bunch_data_xx.GetPalette().SetPalette( std::vector{
      Style().SetColor( kRed ).SetMarker(kOpenCircle),
      Style().SetColor( kBlue ).SetMarker(kOpenSquare),
      Style().SetColor( kGreen+2 ).SetMarker(kOpenTriangleUp),
      Style().SetColor( kViolet+2 ).SetMarker(kOpenTriangleDown),
  } );
  bunch_data_xx.Perform( []( auto& w ){
    w
      .Rebin( std::vector<Qn::AxisD>{
        {"centrality", 1, 10, 40},
      } );
  } );
  bunch_data_xx.SetSliceAxis( Qn::AxisD{ "y", std::vector<double>{ 0, 0.4, 0.6, 0.8, 1, } } );
  // bunch_data_xx.SetProjectionAxis( Qn::AxisD{ "pT", std::vector<double>{ 0, 0.2, 0.4, 0.5, 0.6, 0.8, 1.0, 1.5 } } );
  bunch_data_xx.SetProjectionAxis( Qn::AxisD{ "pT", std::vector<double>{ 0, 0.4, 0.6, 1.0, 1.5 } } );


  auto bunch_data_yy = DoubleDifferential{"v_{1}{F1}",
    file_in,
    std::vector<std::string>{
      std::string{correlation_name}.append("_y1y1"),
    },
    std::vector<double>{2.0}
  };

  bunch_data_yy.GetPalette().SetPalette( std::vector{
      Style().SetColor( kRed ).SetMarker(kFullCircle),
      Style().SetColor( kBlue ).SetMarker(kFullSquare),
      Style().SetColor( kGreen+2 ).SetMarker(kFullTriangleUp),
      Style().SetColor( kViolet+2 ).SetMarker(kFullTriangleDown),

  } );
  bunch_data_yy.Perform( []( auto& w ){
    w
      .Rebin( std::vector<Qn::AxisD>{
        {"centrality", 1, 10, 40},
      } );
  } );
  bunch_data_yy.SetSliceAxis( Qn::AxisD{ "y", std::vector<double>{ 0, 0.4, 0.6, 0.8, 1, } } );
  // bunch_data_yy.SetSliceAxis( Qn::AxisD{ "y", 3, 0.0, 1.2 } );
  // bunch_data_yy.SetProjectionAxis( Qn::AxisD{ "pT", std::vector<double>{ 0, 0.2, 0.4, 0.5, 0.6, 0.8, 1.0, 1.5 } } );
  bunch_data_yy.SetProjectionAxis( Qn::AxisD{ "pT", std::vector<double>{ 0, 0.4, 0.6, 1.0, 1.5 } } );

  auto bunch_model = DoubleDifferential{"No rec.",
    file_model,
    std::vector<std::string>{
      "tru_proton_psi_rp_x1x1",
      "tru_proton_psi_rp_y1y1",
    },
    std::vector<double>{2.0, 2.0}
  };

  bunch_model.GetPalette().SetPalette( std::vector{
      Style().SetColor( kRed ).SetMarker(-2),
      Style().SetColor( kBlue ).SetMarker(-7),
      Style().SetColor( kGreen+2 ).SetMarker(-4),
      Style().SetColor( kViolet+2 ).SetMarker(-2),

  } );

  bunch_model.Perform( []( auto& w ){
    w
      .Rebin( std::vector<Qn::AxisD>{
        {"centrality", 1, 10., 40.},
      } );
    // w.Perform( [](auto& c){ c = Sqrt(c*c); } );
  } );
  bunch_model.SetSliceAxis( Qn::AxisD{ "y", std::vector<double>{ 0, 0.4, 0.6, 0.8, 1, } } );
  bunch_model.SetProjectionAxis( Qn::AxisD{ "pT", std::vector<double>{ 0, 0.2, 0.4, 0.5, 0.6, 0.8, 1.0, 1.5 } } );

  auto leg1 = bunch_data_yy.MakeLegend( "y_{cm}", "", std::vector<double>{0.2, 0.85, 0.65, 0.65} );


  // leg1->AddEntry((*y_data)[0].GetResult()->Clone(), "rec xx", "P");
  // leg1->AddEntry((*y_data)[1].GetResult()->Clone(), "rec yy", "P");
  // leg1->AddEntry((*y_model)[0].GetResult()->Clone(), "model", "L");

  auto plot = Plot( {1000, 1100} );

  auto zero_line_y = new TLine( -0.0, 0.0, 1.2, 0.0 );
  zero_line_y->SetLineStyle(9);

  auto zero_line_pT = new TLine( 0.0, 0.0, 1.5, 0.0 );
  zero_line_pT->SetLineStyle(9);

  auto zero_line_c = new TLine( 0.0, 0.0, 60.0, 0.0 );
  zero_line_c->SetLineStyle(9);

  auto zero_line_r = new TLine( 7100, 0.0, 8200.0, 0.0 );
  zero_line_r->SetLineStyle(9);

  plot.AddSubPlot( std::vector<double>{ 0.0, 0.0, 1.0, 1.0 } )
      .SetXAxis(Axis().SetTitle("p_{T} (GeV/c)").SetLo(0.0).SetHi(1.5))
      .SetYAxis(Axis().SetTitle("v_{1}").SetLo(-0.05).SetHi(0.55))
      .AddText( Text().SetText("BM@N MC Xe+CsI 3.8A GeV").SetPosition({0.25, 0.9}).SetSize(0.04) )
      .AddText( Text().SetText("10-40%").SetPosition({0.25, 0.85}).SetSize(0.035) )
      .AddToPlot( *bunch_data_xx )
      .AddToPlot( *bunch_data_yy )
      .AddToPlot( *bunch_model )
      .AddLine( zero_line_pT )
      .AddLegend( leg1 )
      ;
  plot.Print(output, pdf);
}
