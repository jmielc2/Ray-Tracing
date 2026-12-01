#include "vec3.hpp"
#include "util.hpp"

namespace rt {
	Vec3 Vec3::random() {
		return {random_double(), random_double(), random_double()};
	}

	Vec3 Vec3::random(const double min, const double max) {
		return {random_double(min, max), random_double(min, max), random_double(min, max)};
	}

	std::ostream& operator<<(std::ostream& out, const Vec3& v) {
		return out << '{' << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2] << '}';
	}

	Vec3 random_unit_vector() {
		while (true) {
			Vec3 random = Vec3::random(-1, 1);
			double length_sqrd = random.length_squared();
			if (1e-160 < length_sqrd && length_sqrd <= 1) {
				return random / std::sqrt(length_sqrd);
			}
		}
	}

	Vec3 random_in_unit_disk() {
		while (true) {
			Vec3 random(random_double(-1, 1), random_double(-1, 1), 0);
			if (random.length_squared() < 1) {
				return random;
			}
		}
	}

	Vec3 random_on_hemisphere(const Vec3& normal) {
		Vec3 random = random_unit_vector();
		if (dot(normal, random) <= 0) {
			random *= -1;
		}
		return random;
	}
}
