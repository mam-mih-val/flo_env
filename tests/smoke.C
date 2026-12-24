#include "QnDataFrame.hpp"
#include "ris2.h"
#include "vector_generators.h"
#include "corrections.h"
#include "correlation_helper.h"
#include "bmn_env.h"

void smoke(std::string first, std::string second, std::string third) {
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
