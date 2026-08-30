#ifndef RACING_GRID_H
#define RACING_GRID_H

#include <cassert>
#include <cmath>
#include <type_traits>
#include <unordered_map>
#include <vector>

namespace core {
template <typename T>
class static_grid {
 public:
  static_assert(std::is_default_constructible_v<T>, "T must be default constructible");

  static_grid(std::size_t rows, std::size_t cols, float cell_size)
      : static_grid(rows, cols, cell_size, 0, 0) {}

  static_grid(std::size_t rows, std::size_t cols, float cell_size, float origin_x, float origin_y)
      : origin_x_(origin_x), origin_y_(origin_y), rows_(rows), cols_(cols), cell_size_(cell_size) {
    data_.resize(rows * cols);
  }

  std::size_t rows() const { return rows_; }
  std::size_t cols() const { return cols_; }
  std::size_t cell_size() const { return cell_size_; }

  T& get_cell(float x, float y) { return data_[index(x, y)]; }
  const T& get_cell_c(float x, float y) const { return data_[index(x, y)]; }

 private:
  float origin_x_, origin_y_;
  std::size_t rows_, cols_;
  float cell_size_;
  std::vector<T> data_;

  // finds data_ index of point (x, y)
  std::size_t index(float x, float y) const {
    int32_t i = std::floor((x - origin_x_) / cell_size_);
    int32_t j = std::floor((y - origin_y_) / cell_size_);
    assert(i >= 0 && j >= 0);
    return i * cols() + j;
  }
};

template <typename T>
class dynamic_grid {
 public:
  explicit dynamic_grid(float cell_size) : dynamic_grid(cell_size, 0, 0) {}

  dynamic_grid(float cell_size, float origin_x, float origin_y)
      : cell_size_(cell_size), origin_x_(origin_x), origin_y_(origin_y) {}

  std::size_t cell_size() const { return cell_size_; }

  T& get_cell(float x, float y) { return data_[get_key(x, y)]; }
  const T& get_cell_c(float x, float y) const { return data_[get_key(x, y)]; }

 private:
  using key = uint64_t;

  float cell_size_;
  float origin_x_, origin_y_;

  key get_key(float x, float y) const {
    int32_t i = std::floor((x - origin_x_) / cell_size_);
    int32_t j = std::floor((y - origin_y_) / cell_size_);
    assert(i >= 0 && j >= 0);
    key result = (static_cast<key>(i) << 32ull) | static_cast<key>(j);
    return result;
  }

  std::unordered_map<key, T> data_;
};
}  // namespace core

#endif  // RACING_GRID_H
