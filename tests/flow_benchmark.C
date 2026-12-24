// build/flo tests/flow_benchmark.C input.root
// Generator-level benchmark. Keep I/O and input selection outside the timers.
#include "QnDataFrame.hpp"
#include "correlation_helper.h"
#include "corrections.h"
#include <ctime>
#include <TTreeReaderValue.h>
#include <numeric>

void flow_benchmark(std::string path) {
  TFile input(path.c_str());
  TTreeReader reader("t", &input);
  TTreeReaderValue<ROOT::RVec<float>> phi(reader,"phi"), pt(reader,"pT"), yval(reader,"y");
  TTreeReaderValue<ROOT::RVec<int>> pdg(reader,"pdg");
  struct Event {
    std::vector<float> angles;
    ROOT::RVec<float> rapidity, momentum;
    std::vector<double> weights;
    qvector_t reference;
  };
  std::vector<Event> events;
  size_t tracks = 0;
  while (reader.Next()) {
    auto& e = events.emplace_back();
    for (size_t i=0; i<pdg->size(); ++i) {
      if (pdg->at(i) != 2212) continue;
      e.angles.push_back(phi->at(i));
      e.rapidity.push_back(yval->at(i));
      e.momentum.push_back(pt->at(i));
      e.weights.push_back(1.);
      ++tracks;
    }
    const std::vector<size_t> first{1};
    e.reference = q_vector<std::vector<float>, std::vector<double>>(first)(e.angles, e.weights);
  }
  if (!tracks) throw std::runtime_error("No proton tracks");
  std::cout << events.size() << " events, " << tracks << " protons\n";
  std::vector<size_t> harmonics(16);
  std::iota(harmonics.begin(), harmonics.end(), 1);
  auto generate = u_vector<std::vector<float>>(harmonics);
  std::vector<Qn::AxisD> axes{{"event",1,0,1},{"y",8,-4,4},{"pt",7,0,3.5}};
  correction_container_t<32> bins(axes);
  for (auto& bin : bins)
    bin = {mixing_matrix_t<32>::Identity(), column_t<32>::Constant(0.125)};
  UVectorCorrector<16,uvector_t,float,ROOT::RVec<float>,ROOT::RVec<float>> correct(bins);
  Correlator<std::vector<double>,uvector_t,uvector_t> covariance({{x{},2},{y{},3}});
  Correlator<std::vector<double>,uvector_t,qvector_t,qvector_t> product({{x{},2},{y{},1},{x{},1}});
  ROOT::RVec<ULong64_t> samples(100,1);
  CorrelationHelper fill(axes), corr(axes);
  double fillTime=0, correctionTime=0, productTime=0;
  std::clock_t start;
  for (const auto& e : events) {
    auto u = generate(e.angles);
    start = std::clock();
    for (int i=0; i<8; ++i)
      fill.Exec(0, covariance(u,u), e.weights, samples, 0.5f, e.rapidity, e.momentum);
    fillTime += (std::clock() - start) / double(CLOCKS_PER_SEC);
    start = std::clock();
    auto v = correct(u, 0.5f, e.rapidity, e.momentum);
    correctionTime += (std::clock() - start) / double(CLOCKS_PER_SEC);
    start = std::clock();
    for (int i=0; i<8; ++i)
      corr.Exec(0, product(v,e.reference,e.reference), e.weights, samples, 0.5f, e.rapidity, e.momentum);
    productTime += (std::clock() - start) / double(CLOCKS_PER_SEC);
  }
  std::cout << "CPU seconds (8 covariance fills, correction, 8 correlation fills per event) "
            << fillTime << " " << correctionTime << " " << productTime << std::endl;
  for (auto* helper : {&fill, &corr}) {
    helper->Finalize();
    Qn::DataContainerStatCalculate result(*helper->GetResultPtr());
    for (const auto& bin : result) std::cout << std::hexfloat << bin.Mean() << " ";
    std::cout << std::endl;
  }
}
