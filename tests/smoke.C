#include "QnDataFrame.hpp"
#include "ris2.h"
#include "vector_generators.h"
#include "corrections.h"
#include "correlation_helper.h"
#include "bmn_env.h"
#include "../macro/draw/report_panels.h"

void smoke(std::string first, std::string second, std::string third) {
  TGraphErrors points;
  points.SetPoint(0, 0., NAN);
  points.SetPoint(1, 1., 0.2);
  points.SetPointError(1, 0., 0.01);
  points.SetPoint(2, 2., 0.3);
  points.SetPointError(2, 0., INFINITY);
  run8::removeInvalidPoints(points);
  if (points.GetN() != 1 || points.GetY()[0] != 0.2 || points.GetErrorY(0) != 0.01)
    gSystem->Exit(1);

  using Positions = std::vector<float>;
  using Energies = std::vector<double>;
  const Positions mx{20, 60}, my{-8, 4};
  const auto fill = q_vector_from_positions<Positions, Positions, Energies>({1, 2});
  const auto raw = q_vector_from_positions<Positions, Positions, Energies>({1});
  const auto modified = u_vector_from_positions<Positions, Positions, std::vector<Energies>>({1});
  const auto centroid = fill(mx, my, {1, 3});
  const auto event = raw(mx, my, {1, 3}).at(1);
  const auto rows = modified(mx, my, {{1, 3}, {1, 0}, {0, 0}});
  if (centroid.at(1).x != 50 || centroid.at(1).y != 1 ||
      fill({0}, {20}, {1}).at(2).x != -1 ||
      event.x != 50 || event.y != 1 || event.n_entries != 2 ||
      rows.at(0).at(1).x != event.x || rows.at(0).at(1).y != event.y ||
      rows.at(1).at(1).x != 20 || rows.at(1).at(1).y != -8 ||
      rows.at(1).at(1).n_entries != 1 || rows.at(2).at(1).n_entries != 0)
    gSystem->Exit(1);

  auto values = u_generator(2, [](double x) { return std::cos(x); })({0.f});
  if (values.at(0) != 1 || first != "two words" || second != "a\"b" ||
      !third.empty() || !TClass::GetClass("Correlation<1>")->IsLoaded())
    gSystem->Exit(1);

  const qvector_t q{{1, {2.f, -3.f, 1}}};
  const uvector_t tracks{q, {}, {{1, {1.f, 1.f, 0}}}};
  Correlator<std::vector<double>, uvector_t, qvector_t, qvector_t> product(
      {{x{}, 1}, {y{}, 1}, {x{}, 1}});
  const auto result = product(tracks, q, q);
  if (result.size() != 3 || result[0] != -12 || !std::isnan(result[1]) ||
      !std::isnan(result[2]) || !product({}, q, q).empty())
    gSystem->Exit(1);

  correction_container_t<2> bins(std::vector<Qn::AxisD>{
      {"c", 1, 0, 1}, {"pt", 2, 0, 2}});
  bins[0] = {mixing_matrix_t<2>::Identity(), column_t<2>::Ones()};
  bins[1] = {2 * mixing_matrix_t<2>::Identity(), column_t<2>::Zero()};
  UVectorCorrector<1, uvector_t, float, ROOT::RVec<float>> correct(bins);
  const auto corrected = correct({q, q, q}, 0.5f, {0.5f, 1.5f, -1.f});
  if (corrected[0].at(1).x != 1 || corrected[1].at(1).y != -6 ||
      !corrected[2].empty())
    gSystem->Exit(1);
}
