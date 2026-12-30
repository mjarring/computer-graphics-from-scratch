#pragma once

#include <cmath>

//! A vector with 2 components
struct Vec2 {
  double x_;
  double y_;

  Vec2() {
    this->x_ = 0.0;
    this->y_ = 0.0;
  }

  Vec2(double x, double y) {
    this->x_ = x;
    this->y_ = y;
  }

  static void swap(Vec2* one, Vec2* two) {
    Vec2 temp = *one;
    *one = *two;
    *two = temp;
  }
};

//! A vector with 3 components
struct Vec3 {
  double x_;
  double y_;
  double z_;

  Vec3() {
    this->x_ = 0.0;
    this->y_ = 0.0;
    this->z_ = 0.0;
  }

  Vec3(double x, double y, double z) {
    this->x_ = x;
    this->y_ = y;
    this->z_ = z;
  }

  Vec3& operator+=(const Vec3& rhs) {
    this->x_ += rhs.x_;
    this->y_ += rhs.y_;
    this->z_ += rhs.z_;
    return *this;
  }

  Vec3 operator+(const Vec3& rhs) const {
    Vec3 temp = *this;
    temp += rhs;
    return temp;
  }

  Vec3& operator-=(const Vec3& rhs) {
    this->x_ -= rhs.x_;
    this->y_ -= rhs.y_;
    this->z_ -= rhs.z_;
    return *this;
  }

  Vec3 operator-(const Vec3& rhs) const {
    Vec3 temp = *this;
    temp -= rhs;
    return temp;
  }

  Vec3& operator*=(double scalar) {
    x_ *= scalar;
    y_ *= scalar;
    z_ *= scalar;
    return *this;
  }

  friend Vec3 operator*(Vec3 lhs, double scalar) {
    lhs *= scalar;
    return lhs;
  }

  friend Vec3 operator*(double scalar, Vec3 rhs) {
    rhs *= scalar;
    return rhs;
  }

  Vec3& operator/=(double scalar) {
    x_ /= scalar;
    y_ /= scalar;
    z_ /= scalar;
    return *this;
  }

  friend Vec3 operator/(Vec3 lhs, double scalar) {
    lhs /= scalar;
    return lhs;
  }

  friend Vec3 operator/(double scalar, Vec3 rhs) {
    rhs /= scalar;
    return rhs;
  }

  double length() const { return std::sqrt(x_ * x_ + y_ * y_ + z_ * z_); }

  double lengthSquared() const { return x_ * x_ + y_ * y_ + z_ * z_; }

  static double dot(const Vec3& a, const Vec3& b) {
    return a.x_ * b.x_ + a.y_ * b.y_ + a.z_ * b.z_;
  }

  static Vec3 cross(const Vec3& a, const Vec3& b) {
    return {a.y_ * b.z_ - a.z_ * b.y_, a.z_ * b.x_ - a.x_ * b.z_,
            a.x_ * b.y_ - a.y_ * b.x_};
  }

  static void swap(Vec3* one, Vec3* two) {
    Vec3 temp = *one;
    *one = *two;
    *two = temp;
  }
};

//! @brief A vector with 4 components
struct Vec4 {
  double x_;
  double y_;
  double z_;
  double w_;

  //! @brief Calculate dot product of two vectors
  static double dot(const Vec4& a, const Vec4& b) {
    return a.x_ * b.x_ + a.y_ * b.y_ + a.z_ * b.z_ + a.w_ * b.w_;
  }
};
