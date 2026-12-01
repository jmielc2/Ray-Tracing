#include "util.hpp"

#include <atomic>

namespace rt {
	std::mutex ioMutex;

	namespace {
		// Each thread gets its own generator: sharing one across render threads is a data race
		// and makes every thread contend for the same cache line. Seeds are handed out in the
		// order threads first draw a number, starting from mt19937's default seed, so the main
		// thread (which builds the scene) still sees the same sequence as before.
		std::atomic<std::mt19937::result_type> next_seed{ std::mt19937::default_seed };
		thread_local std::mt19937 generator{ next_seed.fetch_add(1, std::memory_order_relaxed) };
		thread_local std::uniform_real_distribution<double> distribution(0.0, 1.0);
	}

	double random_double() {
		return distribution(generator);
	}

	double random_double(const double min, const double max) {
		return min + (max - min) * random_double();
	}

	int random_int(const int min, const int max) {
		return static_cast<int>(random_double(min, max + 1));
	}
}