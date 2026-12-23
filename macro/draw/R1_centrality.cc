#include "ris2.h"

#include <Rtypes.h>
#include <TAttMarker.h>
#include <string>
#include <vector>

void R1_centrality(std::string file_vert, std::string file_tru,
    std::string output = "R1_centrality.png", std::string style = "", std::string pdf = "") {
  using namespace ris2;
  if (!style.empty()) gROOT->Macro(style.c_str());

  auto x_range = std::vector<double>{ 0, 60 };
  auto y_range = std::vector<double>{ 0, 0.59 };


  auto plot = Plot( {3000, 1100} );

  // **************************
  // F1
  // **************************
  auto R1_f1 = Bunch<ris2::Correlation>{};
  R1_f1
    .AddToBunch(
        "F1(F3,T+)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F1(F3,Tpos).y1y1",
      }
    )
    .AddToBunch(
        "F1(F3,T-)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F1(F3,Tneg).y1y1",
      }
    )
    .AddToBunch(
        "F1(F3,T-)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F1(F2,F3).y1y1",
      }
    )
    .AddToBunch(
        "F1(F3,T+)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F1(F3,Tpos).x1x1",
      }
    )
    .AddToBunch(
        "F1(F3,T-)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F1(F3,Tneg).x1x1",
      }
    )
    .AddToBunch(
        "F1(F3,T-)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F1(F2,F3).x1x1",
      }
    )


    .AddToBunch(
        "F1(F2,F3)"s,
        file_tru,
        std::vector<std::string>{
          "F1_mod_psi_rp_y1y1",
      }, std::vector<double>{2.}
    )
    .AddToBunch(
        "F1(F2,F3)"s,
        file_tru,
        std::vector<std::string>{
          "F1_mod_psi_rp_x1x1",
      }, std::vector<double>{2.}
    )

  ;

  R1_f1.GetPalette().SetPalette( std::vector{
      Style().SetColor( kRed ).SetMarker(kFullCircle),
      Style().SetColor( kBlue ).SetMarker(kFullSquare),
      Style().SetColor( kGreen+2 ).SetMarker(kFullTriangleUp),

      Style().SetColor( kRed ).SetMarker(kOpenCircle),
      Style().SetColor( kBlue ).SetMarker(kOpenSquare),
      Style().SetColor( kGreen+2 ).SetMarker(kOpenTriangleUp),

      Style().SetColor( kBlack ).SetMarker(-1),
      Style().SetColor( kBlack ).SetMarker(-2),
  } );

  (*R1_f1);
  auto leg_f1 = new TLegend( 0.25, 0.55, 0.75, 0.85 );
  leg_f1->AddEntry(R1_f1[6].GetResult()->Clone(), "F1 mod (RP)", "L");
  leg_f1->AddEntry(R1_f1[0].GetResult()->Clone(), "F1(F3,T+)", "P");
  leg_f1->AddEntry(R1_f1[1].GetResult()->Clone(), "F1(F3,T-)", "P");
  leg_f1->AddEntry(R1_f1[2].GetResult()->Clone(), "F1(F2,F3)", "P");

  plot.AddSubPlot( std::vector<double>{ 0.0, 0.0, .33, 1.0 } )
      .SetXAxis(Axis().SetTitle("centrality (%)").SetLo(x_range[0]).SetHi(x_range[1]))
      .SetYAxis(Axis().SetTitle("R_{1}").SetLo(y_range[0]).SetHi(y_range[1]))
      .AddText( Text().SetText("F1").SetPosition({0.25, 0.9}).SetSize(0.05) )
      .AddLegend( leg_f1 )
      .AddToPlot( *R1_f1 );

  // **************************
  // F2
  // **************************
  auto R1_f2 = Bunch<ris2::Correlation>{};
  R1_f2
    .AddToBunch(
        "F2.T+(F1,F3)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F2.Tpos(F1,F3).y1y1",
      }
    )
    .AddToBunch(
        "F2.T-(F1,F3)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F2.Tneg(F1,F3).y1y1",
      }
    )
    .AddToBunch(
        "F2(F2,F3)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F2(F1,F3).y1y1",
      }
    )
    .AddToBunch(
        "F2(F3,T+)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F2.Tpos(F1,F3).x1x1",
      }
    )
    .AddToBunch(
        "F2(F3,T-)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F2.Tneg(F1,F3).x1x1",
      }
    )
    .AddToBunch(
        "F2(F2,F3)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F2(F1,F3).x1x1",
      }
    )

    .AddToBunch(
        "F2(F2,F3)"s,
        file_tru,
        std::vector<std::string>{
          "F2_mod_psi_rp_y1y1",
      }, std::vector<double>{2.}
    )
    .AddToBunch(
        "F2(F2,F3)"s,
        file_tru,
        std::vector<std::string>{
          "F2_mod_psi_rp_x1x1",
      }, std::vector<double>{2.}
    )

  ;

  R1_f2.GetPalette().SetPalette( std::vector{
      Style().SetColor( kRed ).SetMarker(kFullCircle),
      Style().SetColor( kBlue ).SetMarker(kFullSquare),
      Style().SetColor( kGreen+2 ).SetMarker(kFullTriangleUp),

      Style().SetColor( kRed ).SetMarker(kOpenCircle),
      Style().SetColor( kBlue ).SetMarker(kOpenSquare),
      Style().SetColor( kGreen+2 ).SetMarker(kOpenTriangleUp),

      Style().SetColor( kBlack ).SetMarker(-1),
      Style().SetColor( kBlack ).SetMarker(-2),
  } );

  (*R1_f2);
  auto leg_f2 = new TLegend( 0.25, 0.15, 0.75, 0.4 );
  leg_f2->AddEntry(R1_f2[6].GetResult()->Clone(), "F2 mod (RP)", "L");
  leg_f2->AddEntry(R1_f2[0].GetResult()->Clone(), "F2.T+(F1,F3)", "P");
  leg_f2->AddEntry(R1_f2[1].GetResult()->Clone(), "F2.T-(F1,F3)", "P");
  leg_f2->AddEntry(R1_f2[2].GetResult()->Clone(), "F2(F1,F3)", "P");

  plot.AddSubPlot( std::vector<double>{ 0.33, 0.0, .66, 1.0 } )
      .SetXAxis(Axis().SetTitle("centrality (%)").SetLo(x_range[0]).SetHi(x_range[1]))
      .SetYAxis(Axis().SetTitle("R_{1}").SetLo(y_range[0]).SetHi(y_range[1]))
      .AddText( Text().SetText("F2").SetPosition({0.25, 0.9}).SetSize(0.05) )
      .AddLegend( leg_f2 )
      .AddToPlot( *R1_f2 );

  // **************************
  // F3
  // **************************
  auto R1_f3 = Bunch<ris2::Correlation>{};
  R1_f3
    .AddToBunch(
        "F1(F3,T+)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F3(F1,Tpos).y1y1",
      }
    )
    .AddToBunch(
        "F3(F3,T-)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F3(F1,Tneg).y1y1",
      }
    )
    .AddToBunch(
        "F3(F2,F3)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F3(F1,F2).y1y1",
      }
    )

    .AddToBunch(
        "F3(F3,T+)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F3(F1,Tpos).x1x1",
      }
    )
    .AddToBunch(
        "F3(F3,T-)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F3(F1,Tneg).x1x1",
      }
    )
    .AddToBunch(
        "F3(F2,F3)"s,
        file_vert,
        std::vector<std::string>{
          "resolutions/R1.F3(F1,F2).x1x1",
      }
    )

    .AddToBunch(
        "F2(F2,F3)"s,
        file_tru,
        std::vector<std::string>{
          "F3_mod_psi_rp_y1y1",
      }, std::vector<double>{2.}
    )
    .AddToBunch(
        "F2(F2,F3)"s,
        file_tru,
        std::vector<std::string>{
          "F3_mod_psi_rp_x1x1",
      }, std::vector<double>{2.}
    )
  ;

  R1_f3.GetPalette().SetPalette( std::vector{
      Style().SetColor( kRed ).SetMarker(kFullCircle),
      Style().SetColor( kBlue ).SetMarker(kFullSquare),
      Style().SetColor( kGreen+2 ).SetMarker(kFullTriangleUp),

      Style().SetColor( kRed ).SetMarker(kOpenCircle),
      Style().SetColor( kBlue ).SetMarker(kOpenSquare),
      Style().SetColor( kGreen+2 ).SetMarker(kOpenTriangleUp),

      Style().SetColor( kBlack ).SetMarker(-1),
      Style().SetColor( kBlack ).SetMarker(-2),
  } );

  (*R1_f3);
  auto leg_f3 = new TLegend( 0.25, 0.45, 0.75, 0.75 );
  leg_f3->AddEntry(R1_f3[6].GetResult()->Clone(), "F3 mod (RP)", "L");
  leg_f3->AddEntry(R1_f3[0].GetResult()->Clone(), "F3(F1,T+)", "P");
  leg_f3->AddEntry(R1_f3[1].GetResult()->Clone(), "F3(F1,T-)", "P");
  leg_f3->AddEntry(R1_f3[2].GetResult()->Clone(), "F3(F1,F2)", "P");


  plot.AddSubPlot( std::vector<double>{ 0.66, 0.0, 0.999, 1.0 } )
      .SetXAxis(Axis().SetTitle("centrality (%)").SetLo(x_range[0]).SetHi(x_range[1]))
      .SetYAxis(Axis().SetTitle("R_{1}").SetLo(y_range[0]).SetHi(y_range[1]))
      .AddText( Text().SetText("F3").SetPosition({0.25, 0.9}).SetSize(0.05) )
      .AddLegend( leg_f3 )
      .AddToPlot( *R1_f3 );

  plot.Print(output, pdf);
}
