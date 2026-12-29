#ifndef RACING_GRID_H
#define RACING_GRID_H

#include <cassert>
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <unordered_map>
#include <vector>

namespace engine {
template <typename T>
class static_grid {
 public:
  static_assert(std::is_default_constructible_v<T>, "T must be default constructible");

  static_grid(std::size_t rows, std::size_t cols, float cell_width, float cell_height)
      : static_grid(rows, cols, cell_width, cell_height, 0, 0) {}

  static_grid(std::size_t rows, std::size_t cols, float cell_width, float cell_height,
              float origin_x, float origin_y)
      : origin_x_(origin_x),
        origin_y_(origin_y),
        rows_(rows),
        cols_(cols),
        cell_width_(cell_width),
        cell_height_(cell_height) {
    data_.resize(rows * cols);
  }

  std::size_t rows() const { return rows_; }
  std::size_t cols() const { return cols_; }
  float cell_width() const { return cell_width_; }
  float cell_height() const { return cell_height_; }

  T& get_cell(std::size_t index) { return data_[index]; }
  const T& get_cell(std::size_t index) const { return data_[index]; }

  T& get_cell(float x, float y) { return get_cell(index(x, y)); }
  const T& get_cell_c(float x, float y) const { return get_cell(index(x, y)); }
  const T& get_cell(float x, float y) const { return get_cell_c(x, y); }

 private:
  float origin_x_, origin_y_;
  std::size_t rows_, cols_;
  float cell_width_, cell_height_;
  std::vector<T> data_;

  // finds data_ index of point (x, y)
  std::size_t index(float x, float y) const {
    const auto col = std::floor((x - origin_x_) / cell_width_);
    const auto row = std::floor((y - origin_y_) / cell_height_);
    assert(col >= 0.0f && col < static_cast<float>(cols_));
    assert(row >= 0.0f && row < static_cast<float>(rows_));
    return static_cast<std::size_t>(row) * cols_ + static_cast<std::size_t>(col);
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
}  // namespace engine

#endif  // RACING_GRID_H
