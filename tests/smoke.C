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
}
