#pragma once
#include <cmath>
#include <iostream>


namespace math {


    struct Vec3 {
        double x{}, y{}, z{};
        constexpr Vec3() noexcept = default;
        constexpr Vec3(double a, double b, double c) noexcept : x(a), y(b), z(c) {}


        constexpr Vec3 operator+(const Vec3& o) const noexcept { return {x+o.x, y+o.y, z+o.z}; }
        constexpr Vec3 operator-(const Vec3& o) const noexcept { return {x-o.x, y-o.y, z-o.z}; }
        constexpr Vec3 operator*(double s) const noexcept { return {x*s, y*s, z*s}; }
        constexpr Vec3 operator/(double s) const noexcept { return {x/s, y/s, z/s}; }
        Vec3& operator+=(const Vec3& o) noexcept { x+=o.x; y+=o.y; z+=o.z; return *this; }
        Vec3& operator-=(const Vec3& o) noexcept { x-=o.x; y-=o.y; z-=o.z; return *this; }


        double dot(const Vec3& o) const noexcept { return x*o.x + y*o.y + z*o.z; }
        Vec3 cross(const Vec3& o) const noexcept { return { y*o.z - z*o.y, z*o.x - x*o.z, x*o.y - y*o.x }; }
        double norm2() const noexcept { return x*x + y*y + z*z; }
        double norm() const noexcept { return std::sqrt(norm2()); }
        Vec3 normalized() const noexcept { double n = norm(); return n==0? *this : *this / n; }
    };


    inline Vec3 operator*(double s, const Vec3& v) noexcept { return v * s; }


    inline std::ostream& operator<<(std::ostream& os, const Vec3& v){ os<<"("<<v.x<<","<<v.y<<","<<v.z<<")"; return os; }


} // namespace math