#pragma once

#include <cmath>

#include "vector.h"

//! @brief A 3 x 3 matrix
//! Each vector is a row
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

//! @brief A 4 x 4 matrix
//! Each vector is a row
struct Mat4x4 {
  Vec4 i_;
  Vec4 j_;
  Vec4 k_;
  Vec4 l_;

  static Mat4x4 identity() {
    Mat4x4 result = {};
    result.i_ = {1, 0, 0, 0};
    result.j_ = {0, 1, 0, 0};
    result.k_ = {0, 0, 1, 0};
    result.l_ = {0, 0, 0, 1};
    return result;
  }

  static Mat4x4 multiply(Mat4x4 left, Mat4x4 right) {
    Mat4x4 result = {};
    result.i_ = {
        Vec4::dot(left.i_,
                  {right.i_.x_, right.j_.x_, right.k_.x_, right.l_.x_}),
        Vec4::dot(left.i_,
                  {right.i_.y_, right.j_.y_, right.k_.y_, right.l_.y_}),
        Vec4::dot(left.i_,
                  {right.i_.z_, right.j_.z_, right.k_.z_, right.l_.z_}),
        Vec4::dot(left.i_,
                  {right.i_.w_, right.j_.w_, right.k_.w_, right.l_.w_})};
    result.j_ = {
        Vec4::dot(left.j_,
                  {right.i_.x_, right.j_.x_, right.k_.x_, right.l_.x_}),
        Vec4::dot(left.j_,
                  {right.i_.y_, right.j_.y_, right.k_.y_, right.l_.y_}),
        Vec4::dot(left.j_,
                  {right.i_.z_, right.j_.z_, right.k_.z_, right.l_.z_}),
        Vec4::dot(left.j_,
                  {right.i_.w_, right.j_.w_, right.k_.w_, right.l_.w_})};
    result.k_ = {
        Vec4::dot(left.k_,
                  {right.i_.x_, right.j_.x_, right.k_.x_, right.l_.x_}),
        Vec4::dot(left.k_,
                  {right.i_.y_, right.j_.y_, right.k_.y_, right.l_.y_}),
        Vec4::dot(left.k_,
                  {right.i_.z_, right.j_.z_, right.k_.z_, right.l_.z_}),
        Vec4::dot(left.k_,
                  {right.i_.w_, right.j_.w_, right.k_.w_, right.l_.w_})};
    result.l_ = {
        Vec4::dot(left.l_,
                  {right.i_.x_, right.j_.x_, right.k_.x_, right.l_.x_}),
        Vec4::dot(left.l_,
                  {right.i_.y_, right.j_.y_, right.k_.y_, right.l_.y_}),
        Vec4::dot(left.l_,
                  {right.i_.z_, right.j_.z_, right.k_.z_, right.l_.z_}),
        Vec4::dot(left.l_,
                  {right.i_.w_, right.j_.w_, right.k_.w_, right.l_.w_})};
    return result;
  }

  Vec4 multiply(const Vec4& vector) const {
    Vec4 result = {};
    result.x_ = this->i_.x_ * vector.x_ + this->i_.y_ * vector.y_ +
                this->i_.z_ * vector.z_ + this->i_.w_ * vector.w_;
    result.y_ = this->j_.x_ * vector.x_ + this->j_.y_ * vector.y_ +
                this->j_.z_ * vector.z_ + this->j_.w_ * vector.w_;
    result.z_ = this->k_.x_ * vector.x_ + this->k_.y_ * vector.y_ +
                this->k_.z_ * vector.z_ + this->k_.w_ * vector.w_;
    result.w_ = this->l_.x_ * vector.x_ + this->l_.y_ * vector.y_ +
                this->l_.z_ * vector.z_ + this->l_.w_ * vector.w_;
    return result;
  }

  //! @brief Create a homogeneous scale matrix for a scalar
  static Mat4x4 create_scale_matrix(double scalar) {
    const Vec4 scale_i = {scalar, 0, 0, 0};
    const Vec4 scale_j = {0, scalar, 0, 0};
    const Vec4 scale_k = {0, 0, scalar, 0};
    const Vec4 scale_l = {0, 0, 0, 1};
    return {scale_i, scale_j, scale_k, scale_l};
  }

  //! @brief Create a homogeneous rotation matrix for a 3x3 rotation matrix
  static Mat4x4 create_rotation_matrix(Mat3x3 rotation) {
    const Vec4 rotate_i = {rotation.i_.x_, rotation.i_.y_, rotation.i_.z_, 0};
    const Vec4 rotate_j = {rotation.j_.x_, rotation.j_.y_, rotation.j_.z_, 0};
    const Vec4 rotate_k = {rotation.k_.x_, rotation.k_.y_, rotation.k_.z_, 0};
    const Vec4 rotate_l = {0, 0, 0, 1};
    return {rotate_i, rotate_j, rotate_k, rotate_l};
  }

  //! @brief Create a homogeneous translation matrix for a Vec3
  static Mat4x4 create_translation_matrix(Vec3 translation) {
    const Vec4 translate_i = {1, 0, 0, translation.x_};
    const Vec4 translate_j = {0, 1, 0, translation.y_};
    const Vec4 translate_k = {0, 0, 1, translation.z_};
    const Vec4 translate_l = {0, 0, 0, 1};
    return {translate_i, translate_j, translate_k, translate_l};
  }

  //! @brief Create a transform matrix for a rotation around the OY axis
  //! @param degrees Degrees around OY axis to rotate
  static Mat4x4 create_rotation_OY(double degrees) {
    const double pi = 3.1415926535;
    const double cos = std::cos(degrees * pi / 180.0);
    const double sin = std::sin(degrees * pi / 180.0);
    return {{cos, 0, -sin, 0}, {0, 1, 0, 0}, {sin, 0, cos, 0}, {0, 0, 0, 1}};
  }

  //! @brief Transpose this matrix
  Mat4x4 transpose() const {
    Mat4x4 result = {};
    result.i_ = {this->i_.x_, this->j_.x_, this->k_.x_, this->l_.x_};
    result.j_ = {this->i_.y_, this->j_.y_, this->k_.y_, this->l_.y_};
    result.k_ = {this->i_.z_, this->j_.z_, this->k_.z_, this->l_.z_};
    result.l_ = {this->i_.w_, this->j_.w_, this->k_.w_, this->l_.w_};
    return result;
  }
};
