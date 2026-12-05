#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <iomanip>
#include <iostream>
#include <random>
#include <ratio>
#include <span>
#include <string_view>
#include <vector>

#include "basic_types.h"

/*
https://godbolt.org/z/6z19Eh3qq

All compilers use xmm registers in & variant to avoid branches
On 1% and 50% of intersections there are a lot of branch misses and && and if variants are really
bad
On 99% of intersections all variants work almost the same
*/

namespace {

struct aabb {
  float minx, maxx, miny, maxy;
};

struct aabb_pair {
  aabb a, b;
};

bool branch_overlap(const aabb& a, const aabb& b) {
  if (a.minx > b.maxx) {
    return false;
  }
  if (b.minx > a.maxx) {
    return false;
  }
  if (a.miny > b.maxy) {
    return false;
  }
  if (b.miny > a.maxy) {
    return false;
  }
  return true;
}

bool boolean_overlap(const aabb& a, const aabb& b) {
  return (a.minx <= b.maxx) && (b.minx <= a.maxx) && (a.miny <= b.maxy) && (b.miny <= a.maxy);
}

bool bit_overlap(const aabb& a, const aabb& b) {
  return (a.minx <= b.maxx) & (b.minx <= a.maxx) & (a.miny <= b.maxy) & (b.miny <= a.maxy);
}

std::vector<aabb_pair> make_pairs(std::size_t count, int overlap_percent, std::mt19937& rng) {
  constexpr float side = 100.0f;
  constexpr float limit = 1000.0f;
  constexpr aabb reference{.minx = 0.0f, .maxx = side, .miny = 0.0f, .maxy = side};
  using distribution = std::uniform_real_distribution<float>;
  struct interval {
    float min, max;
  };

  const auto sample_interval = [&rng](distribution minima, distribution maxima) {
    interval bounds{};
    do {
      bounds = {.min = minima(rng), .max = maxima(rng)};
    } while (bounds.min >= bounds.max);
    return bounds;
  };

  std::bernoulli_distribution coin(0.5);
  const auto separated_interval = [&] {
    const bool before = coin(rng);
    const auto range = before ? distribution(-limit, 0.0f) : distribution(side, limit);
    interval bounds{};
    do {
      bounds = sample_interval(range, range);
    } while (before ? bounds.max >= 0.0f : bounds.min <= side);
    return bounds;
  };

  const distribution minima(-limit, side);
  const distribution maxima(0.0f, limit);
  const distribution anywhere(-limit, limit);
  const std::size_t hit_count = count * overlap_percent / 100;
  std::vector<aabb_pair> pairs(count);
  pairs.reserve(count);
  for (std::size_t i = 0; i < count; ++i) {
    interval x{}, y{};
    if (i < hit_count) {
      x = sample_interval(minima, maxima);
      y = sample_interval(minima, maxima);
    } else {
      x = separated_interval();
      y = sample_interval(anywhere, anywhere);
      if (coin(rng)) std::swap(x, y);
    }
    pairs[i] = {.a = reference, .b = {.minx = x.min, .maxx = x.max, .miny = y.min, .maxy = y.max}};
  }

  std::shuffle(pairs.begin(), pairs.end(), rng);
  return pairs;
}

struct measurement {
  std::size_t hits;
  double ns_per_pair;
};

template <auto overlaps>
measurement measure(std::span<const aabb_pair> pairs) {
  using clock = std::chrono::steady_clock;

  std::size_t hits = 0;
  const auto start = clock::now();
  for (const auto& [a, b] : pairs) {
    hits += overlaps(a, b);
  }
  const auto elapsed = clock::now() - start;

  const std::chrono::duration<double, std::nano> ns = elapsed;
  return {.hits = hits, .ns_per_pair = ns.count() / static_cast<double>(pairs.size())};
}

}  // namespace

int main(int argc, char** argv) {
  constexpr std::size_t pair_count = 500'000;
  constexpr std::size_t rounds = 20;
  constexpr std::uint32_t seed = 42;

  if (argc == 1) {
    std::cout << "pass rates as number" << '\n';
    std::cout << "<n> rate_1 rate_2 ... rate_n\n";
    return 0;
  }

  const int n = std::stoi(argv[1]);
  std::vector<int> rates(n);
  for (int i = 2; i < argc; ++i) {
    rates[i - 2] = std::stoi(argv[i]);
  }

  struct variant {
    std::string_view name;
    measurement (*run)(std::span<const aabb_pair>);
    std::array<double, rounds> samples{};
  };

  std::array variants{
      variant{.name = "branch", .run = measure<branch_overlap>},
      variant{.name = "boolean with &&", .run = measure<boolean_overlap>},
      variant{.name = "bit with &", .run = measure<bit_overlap>},
  };

  constexpr std::array orders{
      std::array{0, 1, 2}, std::array{1, 2, 0}, std::array{2, 0, 1},
      std::array{2, 1, 0}, std::array{1, 0, 2}, std::array{0, 2, 1},
  };

  for (int rate : rates) {
    std::mt19937 rng(seed);
    const auto pairs = make_pairs(pair_count, rate, rng);

    const std::size_t expected_hits = pair_count * rate / 100;
    for (std::size_t pass = 0; pass <= rounds; ++pass) {

      const auto& order = pass == 0 ? orders.back() : orders[(pass - 1) % orders.size()];
      for (const auto index : order) {
        auto& current = variants[index];
        const auto result = current.run(pairs);
        if (result.hits != expected_hits) {
          std::cerr << current.name << " at " << rate << "% overlap: expected " << expected_hits
                    << " hits, got " << result.hits << '\n';
          return 1;
        }
        if (pass > 0) current.samples[pass - 1] = result.ns_per_pair;
      }
    }

    for (auto& current : variants) {
      std::ranges::sort(current.samples);
      std::cout << current.name << "  overlap=" << rate << "%  pairs=" << pairs.size()
                << "  hits=" << expected_hits << "  runs=" << rounds << std::fixed
                << std::setprecision(3)
                << "  ns/pair: median=" << current.samples.at(current.samples.size() / 2) << "\n";
    }
  }
}
