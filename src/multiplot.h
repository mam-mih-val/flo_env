#ifndef MULTIPLOT_H 
#define MULTIPLOT_H

#include "picture.h"
#include "bunch.h"

namespace ris2{

template<typename... Args>
class ExpansionPlot{

  
  std::tuple<Args...> bunches_;
};

}
#endif // MULTIPLOT_H