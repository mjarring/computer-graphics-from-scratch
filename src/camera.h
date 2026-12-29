#pragma once

#include <vector>

#include "matrix.h"
#include "vector.h"

//! @brief A plane used for clipping
struct ClippingPlane {
  //! @brief The normal of the plane
  Vec3 normal_;
  //! @brief The real number D for this plane
  double d_;
};

//! The camera
struct Camera {
  //! @brief Position of the camera in the scene as Cartesian coordinates in
  //! world space
  Vec3 position_;
  //! @brief Orientation of the camera in the scene as a homogeneous rotation
  //! matrix
  Mat4x4 orientation_;
  //! @brief Planes used for clipping
  std::vector<ClippingPlane> clipping_planes_;

  Camera() {
    this->position_ = {};
    this->orientation_ = Mat4x4::identity();
    this->clipping_planes_ = {};
  }
};
