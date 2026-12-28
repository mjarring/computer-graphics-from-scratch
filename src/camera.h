#pragma once

#include "matrix.h"
#include "vector.h"

//! The camera
struct Camera {
  //! Position of the camera in the scene as Cartesian coordinates in world
  //! space
  Vec3 position_;
  //! Orientation of the camera in the scene as a homogeneous rotation matrix
  Mat4x4 orientation_;

  Camera() {
    this->position_ = {};
    this->orientation_ = Mat4x4::identity();
  }
};
