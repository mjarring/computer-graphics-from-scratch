#pragma once

#include <vector>

#include "color.h"
#include "matrix.h"
#include "vector.h"

//! @brief Triangle used to model the surface of objects in a scene
struct Triangle {
  //! @brief Vertex A of the triangle as an index into vertices list
  size_t a_;
  //! @brief Vertex B of the triangle as an index into vertices list
  size_t b_;
  //! @brief Vertex C of the triangle as an index into the vertices list
  size_t c_;
  //! @brief Color of the triangle
  Color color_;

  Triangle(size_t a, size_t b, size_t c, Color color) {
    this->a_ = a;
    this->b_ = b;
    this->c_ = c;
    this->color_ = color;
  }
};

//! @brief Model describing an object in a scene
struct ObjectModel {
  //! @brief Was this model clipped?
  bool clipped_;
  //! @brief The vertices of this model
  std::vector<Vec3> vertices_;
  //! @brief The triangles on the surface of this model
  std::vector<Triangle> triangles_;
  //! @brief The center of the bounding sphere of this model
  Vec3 bounding_sphere_center_;
  //! @brief The radius of the bounding sphere of this model
  double bounding_sphere_radius_;
};

//! @brief Instance of an object in a scene
struct ObjectInstance {
  //! @brief The model of the object this instance represents
  ObjectModel* model_ = nullptr;
  //! @brief Scale the object by this amount
  double scale_ = 1.0;
  //! @brief Orientation of the object as a homogeneous rotation matrix
  Mat4x4 orientation_ = Mat4x4::identity();
  //! @brief Position of the object as a Vec3 of Cartesian coordinates in world
  //! space
  Vec3 position_ = {};

  ObjectInstance(ObjectModel* model) { this->model_ = model; }

  //! @brief Transformation matrix representing all transformations for this
  //! instance
  Mat4x4 transform() const {
    const Mat4x4 scale = Mat4x4::create_scale_matrix(scale_);
    const Mat4x4 translate = Mat4x4::create_translation_matrix(position_);
    return Mat4x4::multiply(translate, Mat4x4::multiply(orientation_, scale));
  }
};
