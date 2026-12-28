#pragma once

#include "vector.h"

//! A matrix of 3 Vec3
struct Mat3x3 {
  Vec3 i_;
  Vec3 j_;
  Vec3 k_;

  Mat3x3() {
    this->i_ = Vec3();
    this->j_ = Vec3();
    this->k_ = Vec3();
  }

  Mat3x3(Vec3 i, Vec3 j, Vec3 k) {
    this->i_ = i;
    this->j_ = j;
    this->k_ = k;
  }

  Vec3 multiply(Vec3 vector) {
    Vec3 result = Vec3();
    result.x_ = this->i_.x_ * vector.x_ + this->i_.y_ * vector.y_ +
                this->i_.z_ * vector.z_;
    result.y_ = this->j_.x_ * vector.x_ + this->j_.y_ * vector.y_ +
                this->j_.z_ * vector.z_;
    result.z_ = this->k_.x_ * vector.x_ + this->k_.y_ * vector.y_ +
                this->k_.z_ * vector.z_;
    return result;
  }

  static Mat3x3 identity() {
    return Mat3x3(Vec3(1, 0, 0), Vec3(0, 1, 0), Vec3(0, 0, 1));
  }
};
