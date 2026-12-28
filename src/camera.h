#pragma once

#include "matrix.h"
#include "vector.h"

//! The camera
struct Camera {
  //! Position of the camera in the scene
  Vec3 position_;
  //! Orientation of the camera in the scene
  Mat3 orientation_;

  Camera() {
    this->position_ = Vec3();
    this->orientation_ = Mat3();
  }

  Camera(Vec3 position, Mat3 orientation) {
    this->position_ = position;
    this->orientation_ = orientation;
  }
};
