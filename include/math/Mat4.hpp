#pragma once
#include "Vec3.hpp"
#include <array>
#include <cmath>


namespace math {


    struct Mat4 {
        std::array<double,16> m{}; // column-major like OpenGL
        constexpr Mat4() noexcept { m = {0}; m[0]=m[5]=m[10]=m[15]=1.0; }


        static Mat4 identity() noexcept { return Mat4(); }


        static Mat4 perspective(double fovy, double aspect, double znear, double zfar) noexcept {
            Mat4 M;
            double f = 1.0 / std::tan(fovy*0.5);
            M.m = { f/aspect,0,0,0, 0,f,0,0, 0,0,(zfar+znear)/(znear-zfar),-1, 0,0,(2*zfar*znear)/(znear-zfar),0 };
            return M;
        }


        static Mat4 lookAt(const Vec3& eye, const Vec3& center, const Vec3& up) noexcept {
            Vec3 f = (center - eye).normalized();
            Vec3 s = f.cross(up).normalized();
            Vec3 u = s.cross(f);
            Mat4 M;
            M.m = { s.x, u.x, -f.x, 0, s.y, u.y, -f.y, 0, s.z, u.z, -f.z, 0, -s.dot(eye), -u.dot(eye), f.dot(eye), 1 };
            return M;
        }
    };


} // namespace math