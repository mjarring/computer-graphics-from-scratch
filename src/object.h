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
  //! @brief The vertices of this model
  std::vector<Vec3> vertices_;
  //! @brief The triangles on the surface of this model
  std::vector<Triangle> triangles_;
};

//! @brief A transform that can be applied to an ObjectInstance
struct ObjectTransform {
  //! @brief Scale the object by this amount
  double scale_;
  //! @brief Rotate the object using a rotation matrix
  Mat3x3 rotation_;
  //! @brief Translate the object by applying a vector
  Vec3 translation_;

  //! @brief Default transform does not scale, rotate, or translate
  ObjectTransform() {
    this->scale_ = 1.0;
    this->rotation_ = Mat3x3::identity();
    this->translation_ = Vec3();
  }
};

//! @brief Instance of an object in a scene
struct ObjectInstance {
  //! @brief The model of the object this instance represents
  ObjectModel* model_;
  //! @brief Transform applied to this instance
  ObjectTransform transform_;

  ObjectInstance(ObjectModel* model, ObjectTransform transform) {
    this->model_ = model;
    this->transform_ = transform;
  }
};
