#include <gtest/gtest.h>

#include "utils/grid.h"

// TODO: add strong grid tests

TEST(StaticGrid, Construction) {
  engine::static_grid<int> grid(4, 4, 1.0f, 1.0f);

  EXPECT_EQ(grid.rows(), 4);
  EXPECT_EQ(grid.cols(), 4);
  EXPECT_FLOAT_EQ(grid.cell_width(), 1.0f);
  EXPECT_FLOAT_EQ(grid.cell_height(), 1.0f);
}

TEST(StaticGrid, ConstructionWithOrigin) {
  engine::static_grid<int> grid(3, 5, 2.0f, 3.0f, 10.0f, 20.0f);

  EXPECT_EQ(grid.rows(), 3);
  EXPECT_EQ(grid.cols(), 5);
  EXPECT_FLOAT_EQ(grid.cell_width(), 2.0f);
  EXPECT_FLOAT_EQ(grid.cell_height(), 3.0f);
}

TEST(StaticGrid, DefaultInitialized) {
  engine::static_grid<int> grid(2, 2, 1.0f, 1.0f);

  for (std::size_t i = 0; i < grid.rows() * grid.cols(); ++i) {
    EXPECT_EQ(grid.get_cell(i), 0);
  }
}

TEST(StaticGrid, IndexAccess) {
  engine::static_grid<int> grid(3, 3, 1.0f, 1.0f);

  grid.get_cell(0) = 42;
  grid.get_cell(4) = 99;

  EXPECT_EQ(grid.get_cell(0), 42);
  EXPECT_EQ(grid.get_cell(4), 99);
}

TEST(StaticGrid, CoordinateAccess) {
  engine::static_grid<int> grid(4, 4, 10.0f, 10.0f);

  grid.get_cell(5.0f, 5.0f) = 1;
  grid.get_cell(15.0f, 25.0f) = 2;

  EXPECT_EQ(grid.get_cell(5.0f, 5.0f), 1);
  EXPECT_EQ(grid.get_cell(15.0f, 25.0f), 2);
}

TEST(StaticGrid, CoordinateAccessWithOrigin) {
  engine::static_grid<int> grid(4, 4, 10.0f, 10.0f, 100.0f, 200.0f);

  grid.get_cell(105.0f, 205.0f) = 7;

  EXPECT_EQ(grid.get_cell(105.0f, 205.0f), 7);
}

TEST(StaticGrid, ConstAccess) {
  engine::static_grid<int> grid(3, 3, 1.0f, 1.0f);
  grid.get_cell(0) = 10;

  const auto& cref = grid;
  EXPECT_EQ(cref.get_cell(0), 10);
  EXPECT_EQ(cref.get_cell_c(0.5f, 0.5f), 10);
}

TEST(StaticGrid, CustomType) {
  struct cell_data {
    int count = 0;
    float value = 0.0f;
  };

  engine::static_grid<cell_data> grid(2, 2, 1.0f, 1.0f);

  grid.get_cell(0).count = 5;
  grid.get_cell(0).value = 3.14f;

  EXPECT_EQ(grid.get_cell(0).count, 5);
  EXPECT_FLOAT_EQ(grid.get_cell(0).value, 3.14f);
}

TEST(DynamicGrid, Construction) {
  engine::dynamic_grid<int> grid(5.0f);

  EXPECT_EQ(grid.cell_size(), 5);
}

TEST(DynamicGrid, ConstructionWithOrigin) {
  engine::dynamic_grid<int> grid(10.0f, 100.0f, 200.0f);

  EXPECT_EQ(grid.cell_size(), 10);
}

TEST(DynamicGrid, InsertAndRetrieve) {
  engine::dynamic_grid<int> grid(1.0f);

  grid.get_cell(0.5f, 0.5f) = 42;
  grid.get_cell(1.5f, 2.5f) = 99;

  EXPECT_EQ(grid.get_cell(0.5f, 0.5f), 42);
  EXPECT_EQ(grid.get_cell(1.5f, 2.5f), 99);
}

TEST(DynamicGrid, SameCellOverwrite) {
  engine::dynamic_grid<int> grid(10.0f);

  grid.get_cell(1.0f, 1.0f) = 1;
  grid.get_cell(5.0f, 5.0f) = 2;

  EXPECT_EQ(grid.get_cell(1.0f, 1.0f), 2);
}

TEST(DynamicGrid, WithOrigin) {
  engine::dynamic_grid<int> grid(10.0f, 50.0f, 50.0f);

  grid.get_cell(55.0f, 55.0f) = 100;

  EXPECT_EQ(grid.get_cell(55.0f, 55.0f), 100);
}

TEST(DynamicGrid, DifferentCellsIndependent) {
  engine::dynamic_grid<int> grid(1.0f);

  grid.get_cell(0.5f, 0.5f) = 1;
  grid.get_cell(1.5f, 0.5f) = 2;
  grid.get_cell(0.5f, 1.5f) = 3;

  EXPECT_EQ(grid.get_cell(0.5f, 0.5f), 1);
  EXPECT_EQ(grid.get_cell(1.5f, 0.5f), 2);
  EXPECT_EQ(grid.get_cell(0.5f, 1.5f), 3);
}

TEST(DynamicGrid, CustomType) {
  struct cell_data {
    int count = 0;
    float value = 0.0f;
  };

  engine::dynamic_grid<cell_data> grid(5.0f);

  grid.get_cell(2.0f, 2.0f).count = 10;
  grid.get_cell(2.0f, 2.0f).value = 1.5f;

  EXPECT_EQ(grid.get_cell(2.0f, 2.0f).count, 10);
  EXPECT_FLOAT_EQ(grid.get_cell(2.0f, 2.0f).value, 1.5f);
}