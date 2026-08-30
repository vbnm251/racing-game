#ifndef RACING_GRID_H
#define RACING_GRID_H

#include <cmath>
#include <type_traits>
#include <vector>

namespace core {
template <typename T>
class static_grid {
 public:
  static_assert(std::is_default_constructible_v<T>, "T must be default constructible");

  static_grid(float origin_x, float origin_y, std::size_t rows, std::size_t cols,
              std::size_t cell_size)
      : origin_x_(origin_x), origin_y_(origin_y), rows_(rows), cols_(cols), cell_size_(cell_size) {
    data_.resize(rows * cols);
  }

  std::size_t cell_size() const { return cell_size_; }
  std::size_t rows() const { return rows_; }
  std::size_t cols() const { return cols_; }

  T& get_cell(float x, float y) { return data_[index(x, y)]; }

  const T& get_cell_c(float x, float y) const { return data_[index(x, y)]; }

 private:
  float origin_x_, origin_y_;
  std::size_t rows_, cols_;
  std::size_t cell_size_;
  std::vector<T> data_;

  // finds data_ index of point (x, y)
  std::size_t index(float x, float y) {
    int i = std::floor(x - origin_x_) / cell_size_;
    int j = std::floor(y - origin_y_) / cell_size_;
    return i * cols() + j;
  }
};

class dynamic_grid {};
}  // namespace core

#endif  // RACING_GRID_H
