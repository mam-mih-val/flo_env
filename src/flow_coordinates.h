#pragma once

#include <cstddef>
#include <type_traits>
#include <vector>

namespace flow_detail {
template<class T>
double Coordinate(std::size_t i, const T& value) {
  if constexpr (std::is_arithmetic_v<T>)
    return static_cast<double>(value);
  else
    return static_cast<double>(value.at(i));
}

// Reuse one buffer across tracks, keeping event and track axes in booking order.
template<class... Axes>
void SetCoordinates(std::vector<double>& buffer, std::size_t i, const Axes&... axes) {
  buffer.assign({Coordinate(i, axes)...});
}
}
