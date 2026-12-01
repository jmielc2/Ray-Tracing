#pragma once

#include <cmath>
#include <ostream>

#include "util.hpp"

namespace rt {
	// All arithmetic is defined inline in the header so the compiler can inline it at every
	// call site. When these lived in vec3.cpp, every `a + b` or `dot(a, b)` in another
	// translation unit was a real function call that also blocked further optimization.
	class Vec3 {
		double e[3];

	public:
		constexpr Vec3() : e{ 0.0, 0.0, 0.0 } {}
		constexpr Vec3(const double e0, const double e1, const double e2) : e{ e0, e1, e2 } {}

		static Vec3 random();
		static Vec3 random(double min, double max);

		[[nodiscard]] constexpr double x() const { return e[0]; }
		[[nodiscard]] constexpr double y() const { return e[1]; }
		[[nodiscard]] constexpr double z() const { return e[2]; }

		constexpr double operator[](const Axis i) const { return e[to_index(i)]; }
		constexpr double& operator[](const Axis i) { return e[to_index(i)]; }

		constexpr Vec3 operator-() const { return { -e[0], -e[1], -e[2] }; }

		constexpr Vec3& operator+=(const Vec3& v) {
			e[0] += v.e[0];
			e[1] += v.e[1];
			e[2] += v.e[2];
			return *this;
		}

		constexpr Vec3& operator-=(const Vec3& v) {
			e[0] -= v.e[0];
			e[1] -= v.e[1];
			e[2] -= v.e[2];
			return *this;
		}

		constexpr Vec3& operator*=(const double t) {
			e[0] *= t;
			e[1] *= t;
			e[2] *= t;
			return *this;
		}

		// One division and three multiplies instead of three divisions.
		constexpr Vec3& operator/=(const double t) { return *this *= 1.0 / t; }

		[[nodiscard]] constexpr double length_squared() const { return e[0] * e[0] + e[1] * e[1] + e[2] * e[2]; }
		[[nodiscard]] double length() const { return std::sqrt(length_squared()); }

		[[nodiscard]] bool near_zero() const {
			constexpr double s = 1e-8;
			return (std::fabs(e[0]) < s) && (std::fabs(e[1]) < s) && (std::fabs(e[2]) < s);
		}

		friend std::ostream& operator<<(std::ostream& out, const Vec3& v);

		friend constexpr Vec3 operator+(const Vec3& a, const Vec3& b) {
			return { a.e[0] + b.e[0], a.e[1] + b.e[1], a.e[2] + b.e[2] };
		}
		friend constexpr Vec3 operator-(const Vec3& a, const Vec3& b) {
			return { a.e[0] - b.e[0], a.e[1] - b.e[1], a.e[2] - b.e[2] };
		}
		friend constexpr Vec3 operator*(const Vec3& a, const Vec3& b) {
			return { a.e[0] * b.e[0], a.e[1] * b.e[1], a.e[2] * b.e[2] };
		}
		friend constexpr Vec3 operator*(const double t, const Vec3& a) {
			return { a.e[0] * t, a.e[1] * t, a.e[2] * t };
		}
		friend constexpr Vec3 operator*(const Vec3& a, const double t) { return t * a; }
		friend constexpr Vec3 operator/(const Vec3& a, const double t) { return (1.0 / t) * a; }

		friend constexpr double dot(const Vec3& a, const Vec3& b) {
			return a.e[0] * b.e[0] + a.e[1] * b.e[1] + a.e[2] * b.e[2];
		}
		friend constexpr Vec3 cross(const Vec3& a, const Vec3& b) {
			return {
				a.e[1] * b.e[2] - a.e[2] * b.e[1],
				a.e[2] * b.e[0] - a.e[0] * b.e[2],
				a.e[0] * b.e[1] - a.e[1] * b.e[0]
			};
		}
		friend Vec3 normalize(const Vec3& a) { return a / a.length(); }
	};

	using Point3 = Vec3;

	Vec3 random_unit_vector();
	Vec3 random_in_unit_disk();
	Vec3 random_on_hemisphere(const Vec3& normal);

	inline double distance(const Point3& a, const Point3& b) { return (b - a).length(); }

	// Scale the scalar first: one vector multiply instead of two.
	constexpr Vec3 reflect(const Vec3& ray_dir, const Vec3& normal) {
		return ray_dir - (2.0 * dot(ray_dir, normal)) * normal;
	}

	inline Vec3 refract(const Vec3& ray_dir, const Vec3& normal, const double refraction_ratio) {
		const double cos_theta = std::fmin(-dot(ray_dir, normal), 1.0);
		const Vec3 perp_component = refraction_ratio * (ray_dir + cos_theta * normal);
		const Vec3 parallel_component = -std::sqrt(std::fabs(1.0 - perp_component.length_squared())) * normal;
		return perp_component + parallel_component;
	}

	constexpr Vec3 rotate_y(const Vec3& v, const double cos_theta, const double sin_theta) {
		return {
			v.x() * cos_theta + v.z() * sin_theta,
			v.y(),
			v.z() * cos_theta - v.x() * sin_theta
		};
	}

	constexpr Vec3 rotate_x(const Vec3& v, const double cos_theta, const double sin_theta) {
		return {
			v.x(),
			v.y() * cos_theta - v.z() * sin_theta,
			v.z() * cos_theta + v.y() * sin_theta
		};
	}

	constexpr Vec3 rotate_z(const Vec3& v, const double cos_theta, const double sin_theta) {
		return {
			v.x() * cos_theta - v.y() * sin_theta,
			v.y() * cos_theta + v.x() * sin_theta,
			v.z()
		};
	}
}
